#ifndef REDIS_MANAGER_H
#define REDIS_MANAGER_H

#include <QObject>
#include <QString>
#include <QJsonObject>
#include <QThread>
#include <QMutex>
#include <QTimer>
#include <QSocketNotifier>

// 包含线程池管理类头文件
#include "utils/thread_pool_manager.h"
// 包含消息模型头文件
#include "models/message_model.h"

struct redisContext;
struct redisReply;

// RedisManager类，使用Qt事件驱动模式处理Redis通信
class RedisManager : public QObject
{
    Q_OBJECT

private:
    // 私有构造函数（单例模式）
    explicit RedisManager(QObject *parent = nullptr);
    
    // 私有析构函数（单例模式）
    ~RedisManager();
    
    // 单例实例指针
    static RedisManager* m_instance;
    
    // 互斥锁，用于保护单例实例创建
    static QMutex m_instanceMutex;

public:
    // 获取单例实例
    static RedisManager& getInstance();
    
    // 获取单例实例指针
    static RedisManager* getInstancePtr();
    
    // 禁止拷贝构造（单例模式）
    RedisManager(const RedisManager&) = delete;
    
    // 禁止赋值操作（单例模式）
    RedisManager& operator=(const RedisManager&) = delete;

    // 连接Redis服务器
    bool connectToRedis(const QString &host, int port = 6379, const QString &password = QString());
    
    // 断开Redis连接
    void disconnectFromRedis();
    
    // 发布消息到指定频道
    bool publishMessage(const QString &channel, const QJsonObject &message);
    
    // 订阅频道
    bool subscribeChannel(const QString &channel);
    
    // 取消订阅频道
    bool unsubscribeChannel(const QString &channel);
    
    // 检查连接状态
    bool isConnected() const;
    
    // 获取错误信息
    QString getLastError() const;

signals:
    // 连接成功信号
    void connected();
    
    // 连接断开信号
    void disconnected();
    
    // 收到消息信号
    void messageReceived(const QString &channel, const QJsonObject &message);
    
    // 收到聊天消息信号
    void chatMessageReceived(const Message &message);
    
    // 连接错误信号
    void connectionError(const QString &error);

private slots:
    // 处理Redis消息（事件驱动）
    void onRedisMessageReceived();
    
    // 检查连接状态
    void checkConnection();
    
    // 重新连接
    void reconnect();
    
    // 调度重新连接
    void scheduleReconnect();

private:

    // Redis连接上下文
    redisContext *m_context;
    
    // 订阅上下文
    redisContext *m_subscribeContext;
    
    // 连接状态
    bool m_isConnected;
    
    // 订阅状态
    bool m_isSubscribing;
    
    // 最后错误信息
    QString m_lastError;
    
    // 互斥锁：细分为多个锁以减少竞争
    mutable QMutex m_receiveMutex;        // 接收消息锁（保护订阅上下文）
    mutable QMutex m_publishMutex;        // 发送消息锁（保护主上下文）
    mutable QMutex m_subscribeMutex;      // 订阅管理锁（保护订阅频道列表）
    mutable QMutex m_connectionMutex;     // 连接管理锁（保护连接状态和参数）
    mutable QMutex m_statusMutex;         // 状态查询锁（保护状态和错误信息）
    
    // 订阅频道列表，使用引用计数机制
    QMap<QString, int> m_subscribedChannels;
    
    // 连接检查定时器
    QTimer *m_connectionTimer;
    
    // 重连定时器
    QTimer *m_reconnectTimer;
    
    // 消息轮询定时器（临时，将被事件驱动替代）
    QTimer *m_messageTimer;
    
    // 重连尝试次数
    int m_reconnectAttempts;
    
    // 最大重连尝试次数
    int m_maxReconnectAttempts;
    
    // Redis连接参数
    QString m_redisHost;
    int m_redisPort;
    QString m_redisPassword;
    
    // 订阅线程（使用std::thread）
    std::thread *m_subscribeThread;
    
    // 订阅线程运行状态
    bool m_isSubscribeThreadRunning;
    
    // 启动订阅线程（新添加）
    void startSubscribeThread();
    
    // 停止订阅线程（新添加）
    void stopSubscribeThread();
    
    // 订阅线程主函数（新添加，静态函数）
    static void subscribeThreadMain(RedisManager *manager);
    
    // 文件描述符通知器（将被移除）
    QSocketNotifier *m_socketNotifier;
};

#endif // REDIS_MANAGER_H
