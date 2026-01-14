#include "services/redis_manager.h"
#include <QJsonDocument>
#include <QDebug>
#include <QStringList>
#include <errno.h>
#include <unistd.h>
#include <thread>

// 包含hiredis相关的代码
#include <hiredis/hiredis.h>
#include <fcntl.h>

// 初始化静态成员变量
RedisManager* RedisManager::m_instance = nullptr;
QMutex RedisManager::m_instanceMutex;

// 获取单例实例
RedisManager& RedisManager::getInstance() {
    if (!m_instance) {
        QMutexLocker locker(&m_instanceMutex);
        if (!m_instance) {
            m_instance = new RedisManager();
        }
    }
    return *m_instance;
}

// 获取单例实例指针
RedisManager* RedisManager::getInstancePtr() {
    return &RedisManager::getInstance();
}

RedisManager::RedisManager(QObject *parent) 
    : QObject(parent),
      m_context(nullptr),
      m_subscribeContext(nullptr),
      m_isConnected(false),
      m_isSubscribing(false),
      m_lastError(QString()),
      m_reconnectAttempts(0),
      m_maxReconnectAttempts(5),
      m_connectionTimer(new QTimer(this)),
      m_reconnectTimer(new QTimer(this)),
      m_messageTimer(nullptr), // 不再使用消息轮询定时器，直接初始化为nullptr
      m_socketNotifier(nullptr),
      m_subscribeThread(nullptr),
      m_isSubscribeThreadRunning(false),
      m_redisHost("127.0.0.1"),
      m_redisPort(6379),
      m_redisPassword("111")
{
    // 初始化定时器
    m_connectionTimer->setInterval(5000); // 每5秒检查一次连接
    m_connectionTimer->setSingleShot(false);
    connect(m_connectionTimer, &QTimer::timeout, this, &RedisManager::checkConnection, Qt::DirectConnection);
    
    m_reconnectTimer->setSingleShot(true);
    connect(m_reconnectTimer, &QTimer::timeout, this, &RedisManager::reconnect, Qt::DirectConnection);
    
    
    // 不再需要移动到独立线程，直接在当前线程运行
    // Redis消息处理将通过线程池处理
}

RedisManager::~RedisManager()
{
    disconnectFromRedis();
    
    // 清理单例实例
    m_instance = nullptr;
}

bool RedisManager::connectToRedis(const QString &host, int port, const QString &password)
{
    qDebug() << "[Redis] 开始连接Redis服务器: " << host << ":" << port;
    
    // 直接在当前线程中连接Redis，不使用后台线程，确保连接成功后再返回
    QMutexLocker locker(&m_connectionMutex);
    
    // 保存连接参数
    m_redisHost = host;
    m_redisPort = port;
    m_redisPassword = password;
    
    // 如果已经连接，先断开
    if (m_isConnected) {
        qDebug() << "[Redis] 已经连接，先断开现有连接";
        disconnectFromRedis();
    }
    
    // 连接Redis服务器
    qDebug() << "[Redis] 调用redisConnect连接到Redis服务器";
    m_context = redisConnect(host.toUtf8().data(), port);
    if (m_context == nullptr || m_context->err) {
        QString error;
        if (m_context) {
            error = QString("[Redis错误] Redis连接失败: %1").arg(m_context->errstr);
            redisFree(m_context);
            m_context = nullptr;
        } else {
            error = QString("[Redis错误] Redis连接失败: 无法分配上下文");
        }
        m_lastError = error;
        m_isConnected = false;
        qDebug() << error;
        
        // 启动重连机制
        scheduleReconnect();
        
        return false;
    } else {
        qDebug() << "[Redis成功] Redis主连接成功建立";
    }
    
    // 如果设置了密码，进行身份验证
    bool authSuccess = true;
    if (!password.isEmpty()) {
        qDebug() << "[Redis] 正在进行身份验证，密码长度: " << password.length();
        redisReply *reply = (redisReply *)redisCommand(m_context, "AUTH %s", password.toUtf8().data());
        if (reply == nullptr || reply->type == REDIS_REPLY_ERROR) {
            QString error = reply ? QString("[Redis错误] Redis认证失败: %1").arg(reply->str) : "[Redis错误] Redis认证失败: 执行AUTH命令失败";
            m_lastError = error;
            authSuccess = false;
            qDebug() << error;
            if (reply) {
                freeReplyObject(reply);
            }
        } else {
            qDebug() << "[Redis成功] Redis身份验证成功";
            freeReplyObject(reply);
        }
    }
    
    if (authSuccess) {
        // 创建订阅上下文
        qDebug() << "[Redis] 创建Redis订阅上下文";
        m_subscribeContext = redisConnect(host.toUtf8().data(), port);
        bool isSubscribeContextValid = false;
        
        if (m_subscribeContext == nullptr || m_subscribeContext->err) {
            QString error;
            if (m_subscribeContext) {
                error = QString("[Redis错误] Redis订阅连接失败: %1").arg(m_subscribeContext->errstr);
                redisFree(m_subscribeContext);
                m_subscribeContext = nullptr;
            } else {
                error = QString("[Redis错误] Redis订阅连接失败: 无法分配上下文");
            }
            m_lastError = error;
            qDebug() << error;
            
            // 订阅上下文创建失败，主连接也无效
            if (m_context) {
                redisFree(m_context);
                m_context = nullptr;
            }
            m_isConnected = false;
            
            // 启动重连机制
            scheduleReconnect();
            
            return m_isConnected;
        } else {
            qDebug() << "[Redis成功] Redis订阅连接成功建立";
            
            // 订阅上下文认证
            bool subscribeAuthSuccess = true;
            if (!password.isEmpty()) {
                qDebug() << "[Redis] 正在进行订阅上下文身份验证";
                redisReply *reply = (redisReply *)redisCommand(m_subscribeContext, "AUTH %s", password.toUtf8().data());
                if (reply == nullptr || reply->type == REDIS_REPLY_ERROR) {
                    QString error = reply ? QString("[Redis错误] Redis订阅认证失败: %1").arg(reply->str) : "[Redis错误] Redis订阅认证失败: 执行AUTH命令失败";
                    m_lastError = error;
                    subscribeAuthSuccess = false;
                    qDebug() << error;
                    redisFree(m_subscribeContext);
                    m_subscribeContext = nullptr;
                    if (reply) {
                        freeReplyObject(reply);
                    }
                } else {
                    qDebug() << "[Redis成功] Redis订阅身份验证成功";
                    freeReplyObject(reply);
                    isSubscribeContextValid = true;
                }
            } else {
                isSubscribeContextValid = true;
            }
            
            if (!isSubscribeContextValid) {
                // 订阅上下文认证失败，主连接也无效
                qDebug() << "[Redis错误] Redis订阅连接认证失败，关闭主连接";
                if (m_context) {
                    redisFree(m_context);
                    m_context = nullptr;
                }
                m_isConnected = false;
                
                // 启动重连机制
                scheduleReconnect();
                
                return m_isConnected;
            } else {
                qDebug() << "[Redis成功] Redis订阅上下文准备就绪";
            }
        }
        
        // 订阅线程使用阻塞模式，不需要设置超时
        // 注释掉非阻塞模式设置，让订阅连接使用默认的阻塞模式
        // if (m_subscribeContext) {
        //     redisSetTimeout(m_subscribeContext, {0, 100000}); // 100ms超时
        // }
        
        // 身份验证成功，设置连接状态
        m_isConnected = true;
        m_lastError.clear();
        m_reconnectAttempts = 0;
        
        // 启动订阅线程（新的实现方式）
        if (m_subscribeContext) {
            startSubscribeThread();
        }
        
        // 启动定时器
        m_connectionTimer->start();
        qDebug() << "[Redis] m_connectionTimer已启动，m_reconnectTimer地址:" << m_reconnectTimer;
        
        // 不再使用消息轮询定时器，跳过启动
        qDebug() << "[Redis] 不再使用消息轮询定时器，m_messageTimer地址:" << m_messageTimer;
        
        qDebug() << "[Redis成功] Redis连接成功，事件驱动已启动";
        
        // 重新订阅之前的所有频道
        if (!m_subscribedChannels.isEmpty() && m_subscribeContext) {
            qDebug() << "[Redis] 开始重新订阅之前的" << m_subscribedChannels.size() << "个频道";
            for (const QString &channel : m_subscribedChannels.keys()) {
                // 使用redisAppendCommand而不是redisCommand，避免阻塞等待回复
                if (redisAppendCommand(m_subscribeContext, "SUBSCRIBE %s", channel.toUtf8().data()) == REDIS_OK) {
                    qDebug() << "[Redis] 已发送重新订阅命令: " << channel;
                } else {
                    qDebug() << "[Redis错误] 无法发送重新订阅命令: " << channel;
                }
            }
            
            // 刷新所有命令到Redis服务器
            int done = 0;
            if (redisBufferWrite(m_subscribeContext, &done) == REDIS_OK) {
                qDebug() << "[Redis成功] 重新订阅所有频道命令已发送";
            } else {
                qDebug() << "[Redis错误] 无法刷新重新订阅命令缓冲区";
            }
        }
        
        // 连接成功，发送信号
        emit connected();
    } else {
        // 身份验证失败，清理资源
        if (m_context) {
            redisFree(m_context);
            m_context = nullptr;
        }
        m_isConnected = false;
        qDebug() << "[Redis错误] Redis身份验证失败，连接状态设置为: false";
        
        // 启动重连机制
        scheduleReconnect();
    }
    
    // 返回实际连接状态
    return m_isConnected;
}

void RedisManager::reconnect()
{
    QMutexLocker locker(&m_connectionMutex);
    
    if (m_isConnected) {
        return; // 已经连接，无需重连
    }
    
    if (m_reconnectAttempts >= m_maxReconnectAttempts) {
        qDebug() << "[Redis错误] 达到最大重连尝试次数，将在5分钟后继续尝试";
        emit connectionError("Redis连接失败，将在5分钟后继续尝试");
        
        // 达到最大尝试次数后，仍然继续尝试，只是间隔更长
        m_reconnectTimer->start(300000); // 5分钟后继续尝试
        return;
    }
    
    m_reconnectAttempts++;
    qDebug() << "[Redis] 尝试重新连接，尝试次数: " << m_reconnectAttempts << "/" << m_maxReconnectAttempts;
    
    // 断开现有连接
    disconnectFromRedis();
    
    // 重新连接
    bool success = connectToRedis(m_redisHost, m_redisPort, m_redisPassword);
    if (!success) {
        // 重连失败，继续调度下一次重连
        scheduleReconnect();
    }
}

void RedisManager::scheduleReconnect()
{
    QMutexLocker locker(&m_connectionMutex);
    
    if (m_reconnectAttempts >= m_maxReconnectAttempts) {
        return; // 达到最大重连尝试次数
    }
    
    // 指数退避重连策略
    int delay = 1000 * (1 << (m_reconnectAttempts - 1)); // 1s, 2s, 4s, 8s, 16s
    if (delay > 30000) {
        delay = 30000; // 最大延迟30秒
    }
    
    qDebug() << "[Redis] 计划在" << delay << "毫秒后尝试重新连接";
    m_reconnectTimer->start(delay);
}

void RedisManager::disconnectFromRedis()
{
    QMutexLocker locker(&m_connectionMutex);
    
    // 停止连接检查定时器和重连定时器
    m_connectionTimer->stop();
    m_reconnectTimer->stop();
    
    // 停止订阅线程
    stopSubscribeThread();
    
    // 清理QSocketNotifier（兼容旧代码）
    if (m_socketNotifier) {
        m_socketNotifier->deleteLater();
        m_socketNotifier = nullptr;
    }
    
    // 不再使用消息轮询定时器，跳过处理
    
    // 断开订阅连接
    if (m_subscribeContext) {
        redisFree(m_subscribeContext);
        m_subscribeContext = nullptr;
    }
    
    // 断开主连接
    if (m_context) {
        redisFree(m_context);
        m_context = nullptr;
    }
    
    m_isConnected = false;
    m_isSubscribing = false;
    
    // 保留订阅频道列表，以便重新连接时自动重新订阅
    // m_subscribedChannels.clear();
    
    emit disconnected();
    qDebug() << "[Redis] Redis连接已断开，保留订阅频道列表和消息轮询定时器";
}

void RedisManager::startSubscribeThread()
{
    // 使用线程池处理Redis消息，不再使用独立线程
    if (!m_isSubscribeThreadRunning && m_subscribeContext && m_isConnected) {
        m_isSubscribeThreadRunning = true;
        
        // 获取当前对象的指针，用于在任务中检查对象是否仍然存在
        RedisManager* self = this;
        
        // 将消息处理任务提交到线程池
        ThreadPoolManager::getInstance().submitRedisTask([self]() {
            try {
                // 确保RedisManager单例仍然存在且是当前对象
                if (RedisManager::getInstancePtr() != self) {
                    qDebug() << "[Redis] 订阅消息处理任务：RedisManager对象已更改，退出任务";
                    return;
                }
                
                // 循环处理消息
                while (self->m_isSubscribeThreadRunning && self->m_isConnected && self->m_subscribeContext) {
                    // 使用阻塞模式获取消息
                    redisReply *reply = nullptr;
                    int ret = redisGetReply(self->m_subscribeContext, (void **)&reply);
                    
                    if (ret == REDIS_OK && reply) {
                    try {
                        if (reply->type == REDIS_REPLY_ARRAY) {
                            // 确保至少有3个元素
                            if (reply->elements >= 3) {
                                // 检查reply元素是否有效
                                if (reply->element[0] && reply->element[1] && reply->element[2]) {
                                    bool hasValidStrings = true;
                                    
                                    // 检查message类型的元素是否有有效的字符串
                                    if (reply->element[0]->type != REDIS_REPLY_STRING || !reply->element[0]->str) {
                                        hasValidStrings = false;
                                    }
                                    
                                    // 检查channel类型的元素是否有有效的字符串
                                    if (reply->element[1]->type != REDIS_REPLY_STRING || !reply->element[1]->str) {
                                        hasValidStrings = false;
                                    }
                                    
                                    if (hasValidStrings) {
                                        QString messageType = QString(reply->element[0]->str);
                                        QString channel = QString(reply->element[1]->str);
                                        
                                        if (messageType == "message") {
                                            // 检查message内容是否有有效的字符串
                                            if (reply->element[2]->type == REDIS_REPLY_STRING && reply->element[2]->str) {
                                                QString message = QString(reply->element[2]->str);
                                                
                                                qDebug() << "[Redis消息] 频道: " << channel << "，原始消息: " << message;
                                                
                                                // 解析JSON消息
                                                QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8());
                                                if (doc.isObject()) {
                                                    QJsonObject jsonObj = doc.object();
                                                    qDebug() << "[Redis消息] 解析后的JSON: " << QJsonDocument(jsonObj).toJson(QJsonDocument::Compact);
                                                    
                                                    // 发射信号到主线程
                                                    emit self->messageReceived(channel, jsonObj);
                                                    
                                                    // 检查是否是聊天消息
                                                    QString msgType = jsonObj["type"].toString();
                                                    if (msgType == "chat") {
                                                        // 构造Message对象
                                                        Message chatMessage;
                                                        chatMessage.senderId = 0; // 暂时设为0，后续可以从数据库获取
                                                        chatMessage.receiverId = 0; // 暂时设为0，后续可以从数据库获取
                                                        chatMessage.senderUsername = jsonObj["sender"].toString();
                                                        chatMessage.receiverUsername = jsonObj["receiver"].toString();
                                                        chatMessage.content = jsonObj["content"].toString();
                                                        chatMessage.timestamp = QDateTime::fromString(jsonObj["timestamp"].toString(), Qt::ISODate);
                                                        // 使用msg_type字段获取原始消息类型整数
                                                        chatMessage.type = static_cast<MessageType>(jsonObj["msg_type"].toInt());
                                                        
                                                        // 发射聊天消息信号
                                                        emit self->chatMessageReceived(chatMessage);
                                                        qDebug() << "[Redis] 已发射chatMessageReceived信号";
                                                    } else {
                                                        // 安全获取消息类型
                                                        if (jsonObj.contains("type")) {
                                                            qDebug() << "[Redis] 已发射messageReceived信号，消息类型: " << jsonObj["type"].toString();
                                                        } else {
                                                            qDebug() << "[Redis] 已发射messageReceived信号，消息无类型字段";
                                                        }
                                                    }
                                                } else {
                                                    qDebug() << "[Redis错误] 无法解析消息为JSON: " << message;
                                                }
                                            } else {
                                                qDebug() << "[Redis错误] 消息内容无效";
                                            }
                                        } else if (messageType == "subscribe") {
                                            // 订阅确认消息，第三个元素是整数
                                            long long count = reply->element[2]->integer;
                                            qDebug() << "[Redis] 成功订阅频道: " << channel << "，当前订阅频道数量: " << count;
                                        } else if (messageType == "unsubscribe") {
                                            // 取消订阅确认消息，第三个元素是整数
                                            long long count = reply->element[2]->integer;
                                            qDebug() << "[Redis] 成功取消订阅频道: " << channel << "，当前订阅频道数量: " << count;
                                        } else {
                                            qDebug() << "[Redis] 未知消息类型: " << messageType;
                                        }
                                    } else {
                                        qDebug() << "[Redis错误] 无效的Redis回复格式: 缺少有效字符串";
                                    }
                                } else {
                                    qDebug() << "[Redis错误] 无效的Redis回复格式: 缺少必要元素";
                                }
                            } else {
                                qDebug() << "[Redis错误] 无效的Redis回复格式: 元素数量不足，预期至少3个，实际: " << reply->elements;
                            }
                        } else {
                            qDebug() << "[Redis错误] 无效的Redis回复类型: 预期数组类型，实际: " << reply->type;
                        }
                    } catch (const std::exception& e) {
                        qDebug() << "[Redis错误] 处理Redis消息时发生异常: " << e.what();
                    } catch (...) {
                        qDebug() << "[Redis错误] 处理Redis消息时发生未知异常";
                    }
                    
                    // 确保总是释放Redis回复，避免内存泄漏
                    freeReplyObject(reply);
                } else if (ret == REDIS_ERR) {
                        // 检查订阅上下文是否仍然有效
                        if (!self->m_subscribeContext) {
                            break;
                        }
                        
                        // 只在真正的连接错误时才退出循环
                        if (self->m_subscribeContext->err != REDIS_ERR_IO) {
                            qDebug() << "[Redis错误] Redis订阅错误: " << self->m_subscribeContext->errstr << "，错误代码: " << self->m_subscribeContext->err;
                            break;
                        }
                        // 对于I/O错误，短暂休眠后继续尝试
                        std::this_thread::sleep_for(std::chrono::milliseconds(10));
                    } else {
                        // 其他错误，退出循环
                        break;
                    }
                }
                
                qDebug() << "[Redis] 订阅消息处理任务结束";
            } catch (const std::exception& e) {
                qDebug() << "[Redis错误] 订阅消息处理任务发生异常: " << e.what();
            } catch (...) {
                qDebug() << "[Redis错误] 订阅消息处理任务发生未知异常";
            }
        });
        
        qDebug() << "[Redis] 订阅消息处理任务已提交到线程池";
    }
}

void RedisManager::stopSubscribeThread()
{
    // 设置线程停止标志
    m_isSubscribeThreadRunning = false;
    
    qDebug() << "[Redis] 订阅消息处理任务已停止";
}

void RedisManager::onRedisMessageReceived()
{
    // 兼容旧的QSocketNotifier机制，但实际不再使用
    // 新的实现使用独立的订阅线程
    qDebug() << "[Redis] 旧的onRedisMessageReceived被调用，当前使用新的订阅线程机制";
}

void RedisManager::checkConnection()
{
    QMutexLocker locker(&m_subscribeMutex);
    
    if (!m_isConnected) {
        return;
    }
    
    // 检查连接是否仍然有效
    if (m_context && m_context->err) {
        qDebug() << "[Redis错误] Redis连接已断开: " << m_context->errstr;
        m_isConnected = false;
        emit connectionError(QString("Redis连接已断开: %1").arg(m_context->errstr));
        
        // 启动重连机制
        scheduleReconnect();
        return;
    }
    
    // 发送PING命令检查连接
    if (m_context) {
        redisReply *reply = (redisReply *)redisCommand(m_context, "PING");
        if (reply == nullptr) {
            qDebug() << "[Redis错误] PING命令失败，连接可能已断开";
            m_isConnected = false;
            emit connectionError("Redis连接已断开");
            
            // 启动重连机制
            scheduleReconnect();
        } else {
            freeReplyObject(reply);
        }
    }
}

bool RedisManager::publishMessage(const QString &channel, const QJsonObject &message)
{
    QMutexLocker locker(&m_publishMutex);
    
    // 检查连接状态
    if (!m_isConnected || m_context == nullptr) {
        m_lastError = "Redis未连接";
        qDebug() << "[Redis错误] 无法发布消息，Redis未连接";
        return false;
    }
    
    // 序列化JSON对象
    QJsonDocument doc(message);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);
    
    // 发布消息（阻塞模式）
    qDebug() << "[Redis] 开始发布消息到频道: " << channel;
    
    // 使用简单的redisCommand，因为主连接是阻塞模式
    redisReply *reply = (redisReply *)redisCommand(m_context, "PUBLISH %s %s", channel.toUtf8().data(), jsonData.data());
    if (reply == nullptr || reply->type == REDIS_REPLY_ERROR) {
        QString error = reply ? QString("[Redis错误] 发布消息失败: %1").arg(reply->str) : 
                        (m_context->err ? QString("[Redis错误] 发布消息失败: %1").arg(m_context->errstr) : "[Redis错误] 发布消息失败");
        m_lastError = error;
        qDebug() << error;
        if (reply) {
            freeReplyObject(reply);
        }
        return false;
    }
    
    // 发布成功，返回订阅者数量
    long long subscribers = reply->integer;
    qDebug() << "[Redis成功] 消息已发布到频道: " << channel << "，订阅者数量: " << subscribers;
    freeReplyObject(reply);
    return true;
}

bool RedisManager::subscribeChannel(const QString &channel)
{
    // 检查连接状态
    QMutexLocker locker(&m_subscribeMutex);
    
    if (!m_isConnected || m_subscribeContext == nullptr) {
        m_lastError = "Redis未连接或订阅上下文无效";
        return false;
    }
    
    // 检查是否已经订阅该频道
    if (m_subscribedChannels.contains(channel)) {
        // 增加引用计数
        m_subscribedChannels[channel]++;
        qDebug() << "[Redis] 频道" << channel << "引用计数+1，当前计数: " << m_subscribedChannels[channel];
        return true;
    }
    
    // 订阅频道
    qDebug() << "[Redis] 开始订阅频道: " << channel;
    
    // 使用redisAppendCommand而不是redisCommand，避免阻塞等待回复
    // 回复将由线程池中的消息处理循环处理
    if (redisAppendCommand(m_subscribeContext, "SUBSCRIBE %s", channel.toUtf8().data()) != REDIS_OK) {
        QString error = QString("[Redis错误] 订阅频道失败: 无法发送SUBSCRIBE命令");
        m_lastError = error;
        qDebug() << error;
        return false;
    }
    
    // 刷新命令到Redis服务器
    int done = 0;
    if (redisBufferWrite(m_subscribeContext, &done) != REDIS_OK) {
        QString error = QString("[Redis错误] 订阅频道失败: 无法刷新缓冲区");
        m_lastError = error;
        qDebug() << error;
        return false;
    }
    
    // 先将频道添加到订阅列表，订阅确认将由消息处理循环处理
    m_subscribedChannels[channel] = 1; // 设置引用计数为1
    qDebug() << "[Redis] 已将频道添加到订阅列表，当前订阅数: " << m_subscribedChannels.size();
    
    // 订阅命令已发送成功，返回true
    // 实际的订阅确认将由消息处理循环处理
    return true;
}

bool RedisManager::unsubscribeChannel(const QString &channel)
{
    QMutexLocker locker(&m_subscribeMutex);
    
    if (!m_isConnected || m_subscribeContext == nullptr) {
        m_lastError = "Redis未连接或订阅上下文无效";
        return false;
    }
    
    // 检查是否已经订阅该频道
    if (!m_subscribedChannels.contains(channel)) {
        return true;
    }
    
    // 减少引用计数
    m_subscribedChannels[channel]--;
    qDebug() << "[Redis] 频道" << channel << "引用计数-1，当前计数: " << m_subscribedChannels[channel];
    
    // 只有当引用计数为0时，才真正执行Redis的UNSUBSCRIBE命令
    if (m_subscribedChannels[channel] > 0) {
        // 还有其他订阅者，不需要取消订阅
        return true;
    }
    
    // 引用计数为0，执行真正的取消订阅
    qDebug() << "[Redis] 引用计数为0，开始取消订阅频道: " << channel;
    
    // 使用redisAppendCommand而不是redisCommand，避免阻塞等待回复
    // 回复将由线程池中的消息处理循环处理
    if (redisAppendCommand(m_subscribeContext, "UNSUBSCRIBE %s", channel.toUtf8().data()) != REDIS_OK) {
        QString error = QString("[Redis错误] 取消订阅频道失败: 无法发送UNSUBSCRIBE命令");
        m_lastError = error;
        qDebug() << error;
        return false;
    }
    
    // 刷新命令到Redis服务器
    int done = 0;
    if (redisBufferWrite(m_subscribeContext, &done) != REDIS_OK) {
        QString error = QString("[Redis错误] 取消订阅频道失败: 无法刷新缓冲区");
        m_lastError = error;
        qDebug() << error;
        return false;
    }
    
    // 从订阅列表中移除频道
    m_subscribedChannels.remove(channel);
    qDebug() << "[Redis] 已将频道从订阅列表中移除，当前订阅数: " << m_subscribedChannels.size();
    
    // 取消订阅命令已发送成功，返回true
    // 实际的取消订阅确认将由消息处理循环处理
    return true;
}

bool RedisManager::isConnected() const
{
    // 使用const_cast来移除const属性
    QMutexLocker locker(const_cast<QMutex*>(&m_statusMutex));
    return m_isConnected;
}

QString RedisManager::getLastError() const
{
    // 使用const_cast来移除const属性
    QMutexLocker locker(const_cast<QMutex*>(&m_statusMutex));
    return m_lastError;
}

