#include "ui/chat_window.h"
#include "ui_chat_window.h"
#include "services/login_service.h"
#include "services/redis_manager.h"
#include "services/message_service.h"
#include "utils/thread_pool_manager.h"
#include <QCloseEvent>
#include <QJsonObject>
#include <QJsonDocument>
#include <QDateTime>
#include <QScrollBar>
#include <QFontMetrics>
#include <QDebug>

// 定义静态常量
const int ChatWindow::MAX_INPUT_HEIGHT = 120;
const int ChatWindow::MIN_INPUT_HEIGHT = 60;



ChatWindow::ChatWindow(std::unique_ptr<ILoginService> loginService, const UserInfo& contactUser, QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::ChatWindow),
    m_loginService(std::move(loginService)),
    m_contactUser(contactUser),
    m_redisManager(RedisManager::getInstancePtr()),
    m_chatChannel("")
{
    ui->setupUi(this);
    
    // 初始化当前用户信息
    m_currentUser = m_loginService->getCurrentUser();
    
    // 验证用户信息
    if (m_currentUser.username.isEmpty() || m_contactUser.username.isEmpty()) {
        qDebug() << "[ChatWindow错误] 用户信息不完整，无法初始化聊天窗口";
        return;
    }
    
    // 初始化UI
    initUI();
    
    // 初始化Redis
    initRedis();
    
    // 加载历史消息
    loadHistoryMessages();
    
    // 设置窗口标题
    setWindowTitle(QString("聊天 - %1").arg(m_contactUser.nickname.isEmpty() ? m_contactUser.username : m_contactUser.username));
}

ChatWindow::~ChatWindow()
{
    // 断开与RedisManager的信号槽连接
    disconnect(m_redisManager, &RedisManager::messageReceived, this, &ChatWindow::handleRedisMessage);
    
    // 取消Redis频道订阅
    m_redisManager->unsubscribeChannel(m_chatChannel);
    
    delete ui;
}

void ChatWindow::setContactUser(const UserInfo& contactUser)
{
    m_contactUser = contactUser;
    initUI();
}

QString ChatWindow::getContactUsername() const
{
    return m_contactUser.username;
}

void ChatWindow::receiveMessage(const Message& message)
{
    // 使用互斥锁保护消息列表更新
    QMutexLocker locker(&m_messageMutex);
    
    // 将消息添加到列表
    bool isSelf = (message.senderUsername == m_currentUser.username);
    addMessageToList(message, isSelf);
}

void ChatWindow::on_sendButton_clicked()
{
    sendMessage();
}

void ChatWindow::on_messageInputEdit_textChanged()
{
    adjustMessageInputHeight();
}

void ChatWindow::handleRedisMessage(const QString &channel, const QJsonObject &messageObj)
{
    // 检查是否是当前聊天频道的消息
    if (channel != m_chatChannel) {
        return;
    }
    
    // 解析消息
    Message message;
    message.senderUsername = messageObj["sender"].toString();
    message.receiverUsername = messageObj["receiver"].toString();
    message.content = messageObj["content"].toString();
    
    // 安全获取timestamp字段
    if (messageObj.contains("timestamp")) {
        message.timestamp = QDateTime::fromString(messageObj["timestamp"].toString(), Qt::ISODate);
    } else {
        message.timestamp = QDateTime::currentDateTime();
    }
    
    // 安全获取type字段
    message.type = MessageType::TEXT;
    if (messageObj.contains("type")) {
        message.type = static_cast<MessageType>(messageObj["type"].toInt());
    }
    
    // 只处理发给自己的消息
    if (message.receiverUsername != m_currentUser.username) {
        return;
    }
    
    // 填充发送者信息
    if (message.senderUsername == m_currentUser.username) {
        // 自己发送的消息
        message.sender = m_currentUser;
    } else {
        // 对方发送的消息，使用联系人信息
        message.sender = m_contactUser;
    }
    
    // 填充接收者信息
    message.receiver = m_currentUser;
    
    // 确保在主线程中更新UI
    QMetaObject::invokeMethod(this, [this, message]() {
        receiveMessage(message);
    }, Qt::QueuedConnection);
}

void ChatWindow::closeEvent(QCloseEvent *event)
{
    emit chatWindowClosed(m_contactUser.username);
    event->accept();
}

void ChatWindow::adjustMessageInputHeight()
{
    int newHeight = calculateInputHeight();
    ui->messageInputEdit->setFixedHeight(newHeight);
}

void ChatWindow::loadHistoryMessages()
{
    // 在后台线程中加载历史消息
    QThreadPool::globalInstance()->start([this]() {
        // 获取历史消息
        QList<Message> historyMessages = m_loginService->getMessageHistory(m_contactUser.username, 50);
        
        // 在主线程中更新UI
        QMetaObject::invokeMethod(this, [this, historyMessages]() {
            // 清空消息列表
            ui->messageListWidget->clear();
            
            // 添加历史消息
            for (const Message& message : historyMessages) {
                bool isSelf = (message.senderUsername == m_currentUser.username);
                addMessageToList(message, isSelf);
            }
            
            // 滚动到底部
            ui->messageListWidget->scrollToBottom();
        });
    });
}

void ChatWindow::initUI()
{
    // 设置联系人名称
    ui->contactNameLabel->setText(m_contactUser.nickname.isEmpty() ? m_contactUser.username : m_contactUser.nickname);
    
    // 隐藏联系人状态（去除"在线"信息）
    ui->statusLabel->hide();
    
    // 初始化消息输入框
    ui->messageInputEdit->setFixedHeight(MIN_INPUT_HEIGHT);
    
    // 设置发送按钮为默认按钮
    ui->sendButton->setDefault(true);
    
    // 连接信号槽
    connect(ui->messageInputEdit, &QTextEdit::textChanged, this, &ChatWindow::adjustMessageInputHeight);
    
    // 调整消息输入框高度
    adjustMessageInputHeight();
}

void ChatWindow::sendMessage()
{
    // 获取消息内容
    QString content = ui->messageInputEdit->toPlainText().trimmed();
    if (content.isEmpty()) {
        return;
    }
    
    // 创建消息对象
    Message message;
    message.senderUsername = m_currentUser.username;
    message.receiverUsername = m_contactUser.username;
    message.content = content;
    message.timestamp = QDateTime::currentDateTime();
    message.type = MessageType::TEXT;
    
    // 填充完整的发送者和接收者信息
    message.sender = m_currentUser;
    message.receiver = m_contactUser;
    
    // 清空输入框
    ui->messageInputEdit->clear();
    
    // 将消息添加到列表
    addMessageToList(message, true);
    
    // 使用Redis发送消息
    QJsonObject messageObj;
    messageObj["sender"] = message.senderUsername;
    messageObj["receiver"] = message.receiverUsername;
    messageObj["content"] = message.content;
    messageObj["timestamp"] = message.timestamp.toString(Qt::ISODate);
    messageObj["type"] = "chat"; // 设置消息类型为"chat"字符串，以便RedisManager识别
    messageObj["msg_type"] = static_cast<int>(message.type); // 保留原始消息类型整数
    
    // 发送消息到Redis频道
    m_redisManager->publishMessage(m_chatChannel, messageObj);
    
    // 保存消息到数据库
    QThreadPool::globalInstance()->start([this, message]() {
        m_loginService->sendMessage(message.receiverUsername, message.content, message.type);
    });
    
    // 发送消息发送信号
    emit messageSent(message);
}

void ChatWindow::addMessageToList(const Message& message, bool isSelf)
{
    // 创建消息项
    QListWidgetItem* item = new QListWidgetItem();
    
    // 格式化消息显示
    QString messageText = formatMessage(message);
    
    // 设置消息样式
    if (isSelf) {
        // 自己发送的消息，靠右显示
        item->setTextAlignment(Qt::AlignRight);
        item->setText(messageText);
    } else {
        // 对方发送的消息，靠左显示
        item->setTextAlignment(Qt::AlignLeft);
        item->setText(messageText);
    }
    
    // 添加到消息列表
    ui->messageListWidget->addItem(item);
    
    // 滚动到底部
    ui->messageListWidget->scrollToBottom();
}

QString ChatWindow::formatMessage(const Message& message) const
{
    // 构建发送者信息：昵称（用户名）
    QString senderInfo;
    if (message.sender.nickname.isEmpty()) {
        senderInfo = message.sender.username;
    } else {
        senderInfo = QString("%1 (%2)").arg(message.sender.nickname).arg(message.sender.username);
    }
    
    // 格式化为：昵称（用户名）：消息
    return QString("%1：%2").arg(senderInfo).arg(message.content);
}

QString ChatWindow::getCurrentTime() const
{
    return QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
}

void ChatWindow::initRedis()
{
    // 获取聊天频道名称
    m_chatChannel = getChatChannel(m_currentUser.username, m_contactUser.username);
    
    // 订阅聊天频道
    m_redisManager->subscribeChannel(m_chatChannel);
    
    // 连接Redis消息信号，使用QueuedConnection确保UI更新在主线程执行
    connect(m_redisManager, &RedisManager::messageReceived, this, &ChatWindow::handleRedisMessage, Qt::QueuedConnection);
}

int ChatWindow::calculateInputHeight()
{
    // 获取文本内容
    QString text = ui->messageInputEdit->toPlainText();
    
    // 获取字体
    QFont font = ui->messageInputEdit->font();
    
    // 创建字体度量对象
    QFontMetrics metrics(font);
    
    // 计算文本高度
    QRect rect = metrics.boundingRect(QRect(0, 0, ui->messageInputEdit->width() - 30, 1000), Qt::TextWordWrap, text);
    int height = rect.height() + 20; // 加上内边距
    
    // 限制高度范围
    height = qMax(MIN_INPUT_HEIGHT, height);
    height = qMin(MAX_INPUT_HEIGHT, height);
    
    return height;
}

QString ChatWindow::getChatChannel(const QString& username1, const QString& username2) const
{
    // 按字母顺序排序用户名，确保聊天频道名称唯一
    if (username1 < username2) {
        return QString("chat:%1:%2").arg(username1).arg(username2);
    } else {
        return QString("chat:%1:%2").arg(username2).arg(username1);
    }
}

