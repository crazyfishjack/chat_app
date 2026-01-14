#include "services/message_service.h"
#include <QDateTime>
#include "services/database_manager.h"
#include "services/redis_manager.h"

MessageService* MessageService::m_instance = nullptr;

MessageService::MessageService() : m_isLoggedIn(false) {
    m_currentUser.userId = 0;
    m_currentUser.username = "";
    m_currentUser.nickname = "";
    m_currentUser.avatar = "";
    m_currentUser.token = "";
}

MessageService& MessageService::getInstance() {
    if (!m_instance) {
        m_instance = new MessageService();
    }
    return *m_instance;
}

void MessageService::setCurrentUser(const UserInfo& user) {
    m_currentUser = user;
}

void MessageService::setLoggedIn(bool loggedIn) {
    m_isLoggedIn = loggedIn;
}

bool MessageService::sendMessage(const QString &receiverUsername, const QString &content, MessageType type) {
    if (!m_isLoggedIn || m_currentUser.userId == 0) {
        return false;
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    // 检查接收者是否存在
    QString userQuery = QString("SELECT id FROM users WHERE username = '%1' AND status = 1").arg(receiverUsername);
    QSqlQuery userResult = dbManager.executeQuery(userQuery);
    if (!userResult.next()) {
        return false; // 接收者不存在
    }
    
    int receiverId = userResult.value("id").toInt();
    
    // 调用重载的发送消息方法
    return sendMessage(receiverId, content, type);
}

bool MessageService::sendMessage(int receiverId, const QString &content, MessageType type) {
    if (!m_isLoggedIn || m_currentUser.userId == 0) {
        return false;
    }
    
    if (content.trimmed().isEmpty()) {
        return false; // 消息内容不能为空
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    if (!dbManager.isConnected()) {
        return false;
    }
    
    // 转换消息类型为数据库存储格式
    QString typeStr = "text";
    switch (type) {
    case MessageType::TEXT:
        typeStr = "text";
        break;
    case MessageType::EMOJI:
        typeStr = "emoji";
        break;
    case MessageType::IMAGE:
        typeStr = "image";
        break;
    case MessageType::FILE:
        typeStr = "file";
        break;
    }
    
    // 插入消息记录
    QString insertQuery = QString(
        "INSERT INTO messages (sender_id, receiver_id, content, type, status) VALUES (%1, %2, '%3', '%4', 'sent')"
    )
    .arg(QString::number(m_currentUser.userId))
    .arg(QString::number(receiverId))
    .arg(content)
    .arg(typeStr);
    
    return dbManager.execute(insertQuery);
}

QList<Message> MessageService::getMessageHistory(const QString &contactUsername, int limit, int offset) {
    if (!m_isLoggedIn || m_currentUser.userId == 0) {
        return QList<Message>();
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    // 检查联系人是否存在
    QString userQuery = QString("SELECT id FROM users WHERE username = '%1' AND status = 1").arg(contactUsername);
    QSqlQuery userResult = dbManager.executeQuery(userQuery);
    if (!userResult.next()) {
        return QList<Message>(); // 联系人不存在
    }
    
    int contactId = userResult.value("id").toInt();
    
    // 检查联系人关系是否存在
    QString contactQuery = QString(
        "SELECT id FROM contacts WHERE user_id = %1 AND contact_user_id = %2"
    ).arg(QString::number(m_currentUser.userId)).arg(QString::number(contactId));
    QSqlQuery contactResult = dbManager.executeQuery(contactQuery);
    
    // 这里不直接返回空列表，而是返回特殊的消息历史
    // 上层UI会根据返回的消息列表是否为空以及联系人是否存在来判断是否显示"对方已将你删除"
    
    // 调用重载的获取消息历史方法
    return getMessageHistory(contactId, limit, offset);
}

QList<Message> MessageService::getMessageHistory(int contactId, int limit, int offset) {
    QList<Message> messages;
    
    if (!m_isLoggedIn || m_currentUser.userId == 0) {
        return messages;
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    if (!dbManager.isConnected()) {
        return messages;
    }
    
    // 查询聊天记录，包括双方发送的消息
    QString queryStr = QString(
        "SELECT m.id, m.sender_id, m.receiver_id, m.content, m.type, m.status, m.created_at, m.updated_at, "
        "us.username AS sender_username, us.nickname AS sender_nickname, us.avatar AS sender_avatar, "
        "ur.username AS receiver_username, ur.nickname AS receiver_nickname, ur.avatar AS receiver_avatar "
        "FROM messages m "
        "JOIN users us ON m.sender_id = us.id "
        "JOIN users ur ON m.receiver_id = ur.id "
        "WHERE (m.sender_id = %1 AND m.receiver_id = %2) OR (m.sender_id = %3 AND m.receiver_id = %4) "
        "ORDER BY m.created_at ASC "
        "LIMIT %5 OFFSET %6"
    )
    .arg(QString::number(m_currentUser.userId))
    .arg(QString::number(contactId))
    .arg(QString::number(contactId))
    .arg(QString::number(m_currentUser.userId))
    .arg(QString::number(limit))
    .arg(QString::number(offset));
    
    QSqlQuery query = dbManager.executeQuery(queryStr);
    
    while (query.next()) {
        Message message;
        message.id = query.value("id").toInt();
        message.senderId = query.value("sender_id").toInt();
        message.receiverId = query.value("receiver_id").toInt();
        message.content = query.value("content").toString();
        
        // 转换消息类型
        QString typeStr = query.value("type").toString();
        if (typeStr == "text") {
            message.type = MessageType::TEXT;
        } else if (typeStr == "emoji") {
            message.type = MessageType::EMOJI;
        } else if (typeStr == "image") {
            message.type = MessageType::IMAGE;
        } else if (typeStr == "file") {
            message.type = MessageType::FILE;
        } else {
            message.type = MessageType::TEXT;
        }
        
        // 转换消息状态
        QString statusStr = query.value("status").toString();
        if (statusStr == "sent") {
            message.status = MessageStatus::SENT;
        } else if (statusStr == "delivered") {
            message.status = MessageStatus::DELIVERED;
        } else if (statusStr == "read") {
            message.status = MessageStatus::READ;
        } else {
            message.status = MessageStatus::SENT;
        }
        
        message.createdAt = query.value("created_at").toDateTime();
        message.updatedAt = query.value("updated_at").toDateTime();
        
        // 设置发送者信息
        message.sender.userId = message.senderId;
        message.sender.username = query.value("sender_username").toString();
        message.sender.nickname = query.value("sender_nickname").toString();
        message.sender.avatar = query.value("sender_avatar").toString();
        
        // 设置接收者信息
        message.receiver.userId = message.receiverId;
        message.receiver.username = query.value("receiver_username").toString();
        message.receiver.nickname = query.value("receiver_nickname").toString();
        message.receiver.avatar = query.value("receiver_avatar").toString();
        
        messages.append(message);
    }
    
    return messages;
}

bool MessageService::updateMessageStatus(int messageId, MessageStatus status) {
    if (!m_isLoggedIn || m_currentUser.userId == 0) {
        return false;
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    if (!dbManager.isConnected()) {
        return false;
    }
    
    // 转换消息状态为数据库存储格式
    QString statusStr = "sent";
    switch (status) {
    case MessageStatus::SENT:
        statusStr = "sent";
        break;
    case MessageStatus::DELIVERED:
        statusStr = "delivered";
        break;
    case MessageStatus::READ:
        statusStr = "read";
        break;
    }
    
    // 更新消息状态
    QString updateQuery = QString(
        "UPDATE messages SET status = '%1' WHERE id = %2"
    )
    .arg(statusStr)
    .arg(QString::number(messageId));
    
    return dbManager.execute(updateQuery);
}

bool MessageService::updateMessagesStatus(const QList<int> &messageIds, MessageStatus status) {
    if (!m_isLoggedIn || m_currentUser.userId == 0 || messageIds.isEmpty()) {
        return false;
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    if (!dbManager.isConnected()) {
        return false;
    }
    
    // 转换消息状态为数据库存储格式
    QString statusStr = "sent";
    switch (status) {
    case MessageStatus::SENT:
        statusStr = "sent";
        break;
    case MessageStatus::DELIVERED:
        statusStr = "delivered";
        break;
    case MessageStatus::READ:
        statusStr = "read";
        break;
    }
    
    // 构建消息ID列表字符串
    QString messageIdList;
    for (int i = 0; i < messageIds.size(); ++i) {
        messageIdList += QString::number(messageIds[i]);
        if (i < messageIds.size() - 1) {
            messageIdList += ",";
        }
    }
    
    // 更新多条消息状态
    QString updateQuery = QString(
        "UPDATE messages SET status = '%1' WHERE id IN (%2)"
    )
    .arg(statusStr)
    .arg(messageIdList);
    
    return dbManager.execute(updateQuery);
}

QList<Message> MessageService::getUnreadMessages() {
    QList<Message> messages;
    
    if (!m_isLoggedIn || m_currentUser.userId == 0) {
        return messages;
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    if (!dbManager.isConnected()) {
        return messages;
    }
    
    // 查询未读消息
    QString queryStr = QString(
        "SELECT m.id, m.sender_id, m.receiver_id, m.content, m.type, m.status, m.created_at, m.updated_at, "
        "us.username AS sender_username, us.nickname AS sender_nickname, us.avatar AS sender_avatar, "
        "ur.username AS receiver_username, ur.nickname AS receiver_nickname, ur.avatar AS receiver_avatar "
        "FROM messages m "
        "JOIN users us ON m.sender_id = us.id "
        "JOIN users ur ON m.receiver_id = ur.id "
        "WHERE m.receiver_id = %1 AND m.status != 'read' "
        "ORDER BY m.created_at ASC"
    ).arg(QString::number(m_currentUser.userId));
    
    QSqlQuery query = dbManager.executeQuery(queryStr);
    
    while (query.next()) {
        Message message;
        message.id = query.value("id").toInt();
        message.senderId = query.value("sender_id").toInt();
        message.receiverId = query.value("receiver_id").toInt();
        message.content = query.value("content").toString();
        
        // 转换消息类型
        QString typeStr = query.value("type").toString();
        if (typeStr == "text") {
            message.type = MessageType::TEXT;
        } else if (typeStr == "emoji") {
            message.type = MessageType::EMOJI;
        } else if (typeStr == "image") {
            message.type = MessageType::IMAGE;
        } else if (typeStr == "file") {
            message.type = MessageType::FILE;
        } else {
            message.type = MessageType::TEXT;
        }
        
        // 转换消息状态
        QString statusStr = query.value("status").toString();
        if (statusStr == "sent") {
            message.status = MessageStatus::SENT;
        } else if (statusStr == "delivered") {
            message.status = MessageStatus::DELIVERED;
        } else if (statusStr == "read") {
            message.status = MessageStatus::READ;
        } else {
            message.status = MessageStatus::SENT;
        }
        
        message.createdAt = query.value("created_at").toDateTime();
        message.updatedAt = query.value("updated_at").toDateTime();
        
        // 设置发送者信息
        message.sender.userId = message.senderId;
        message.sender.username = query.value("sender_username").toString();
        message.sender.nickname = query.value("sender_nickname").toString();
        message.sender.avatar = query.value("sender_avatar").toString();
        
        // 设置接收者信息
        message.receiver.userId = message.receiverId;
        message.receiver.username = query.value("receiver_username").toString();
        message.receiver.nickname = query.value("receiver_nickname").toString();
        message.receiver.avatar = query.value("receiver_avatar").toString();
        
        messages.append(message);
    }
    
    return messages;
}

int MessageService::getUnreadMessageCount() {
    if (!m_isLoggedIn || m_currentUser.userId == 0) {
        return 0;
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    if (!dbManager.isConnected()) {
        return 0;
    }
    
    QString countQuery = QString(
        "SELECT COUNT(*) FROM messages WHERE receiver_id = %1 AND status != 'read'"
    ).arg(m_currentUser.userId);
    
    QSqlQuery countResult = dbManager.executeQuery(countQuery);
    if (countResult.next()) {
        return countResult.value(0).toInt();
    }
    
    return 0;
}