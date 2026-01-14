#include "services/friend_request_service.h"
#include <QDateTime>
#include <QJsonDocument>
#include "services/database_manager.h"
#include "services/redis_manager.h"

FriendRequestService* FriendRequestService::m_instance = nullptr;

FriendRequestService::FriendRequestService() : m_isLoggedIn(false) {
    m_currentUser.userId = 0;
    m_currentUser.username = "";
    m_currentUser.nickname = "";
    m_currentUser.avatar = "";
    m_currentUser.token = "";
}

FriendRequestService& FriendRequestService::getInstance() {
    if (!m_instance) {
        m_instance = new FriendRequestService();
    }
    return *m_instance;
}

void FriendRequestService::setCurrentUser(const UserInfo& user) {
    m_currentUser = user;
}

void FriendRequestService::setLoggedIn(bool loggedIn) {
    m_isLoggedIn = loggedIn;
}

FriendRequestService::SendFriendRequestResult FriendRequestService::sendFriendRequest(const QString &username) {
    // 检查用户是否已登录
    if (!m_isLoggedIn || m_currentUser.userId == 0) {
        qDebug() << "发送好友请求失败：用户未登录或用户ID无效";
        return SendFriendRequestResult::NOT_LOGGED_IN;
    }
    
    // 检查用户名是否为空
    if (username.trimmed().isEmpty()) {
        qDebug() << "发送好友请求失败：用户名不能为空";
        return SendFriendRequestResult::INVALID_USERNAME;
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    // 检查数据库连接是否正常
    if (!dbManager.isConnected()) {
        qDebug() << "发送好友请求失败：数据库未连接";
        return SendFriendRequestResult::DATABASE_ERROR;
    }
    
    // 检查用户是否存在
    QString userQuery = QString("SELECT id FROM users WHERE username = '%1' AND status = 1").arg(username);
    QSqlQuery userResult = dbManager.executeQuery(userQuery);
    
    if (!userResult.next()) {
        qDebug() << "发送好友请求失败：用户" << username << "不存在或状态异常";
        return SendFriendRequestResult::USER_NOT_FOUND; // 用户不存在
    }
    
    int receiverId = userResult.value("id").toInt();
    qDebug() << "发送好友请求：接收者ID为" << receiverId;
    
    // 不能添加自己为好友
    if (receiverId == m_currentUser.userId) {
        qDebug() << "发送好友请求失败：不能添加自己为好友";
        return SendFriendRequestResult::CANNOT_ADD_SELF;
    }
    
    // 检查是否已经是联系人
    QString contactQuery = QString(
        "SELECT id FROM contacts WHERE user_id = %1 AND contact_user_id = %2"
    ).arg(QString::number(m_currentUser.userId)).arg(QString::number(receiverId));
    QSqlQuery contactResult = dbManager.executeQuery(contactQuery);
    
    if (contactResult.next()) {
        qDebug() << "发送好友请求失败：已经是联系人";
        return SendFriendRequestResult::ALREADY_CONTACT; // 已经是联系人
    }
    
    // 检查是否已经发送过好友请求
    QString requestQuery = QString(
        "SELECT id FROM friend_requests WHERE sender_id = %1 AND receiver_id = %2 AND status = 'pending'"
    ).arg(QString::number(m_currentUser.userId)).arg(QString::number(receiverId));
    QSqlQuery requestResult = dbManager.executeQuery(requestQuery);
    
    if (requestResult.next()) {
        qDebug() << "发送好友请求失败：已经发送过好友请求";
        return SendFriendRequestResult::ALREADY_REQUESTED; // 已经发送过请求
    }
    
    // 插入好友请求
    QString insertQuery = QString(
        "INSERT INTO friend_requests (sender_id, receiver_id) VALUES (%1, %2)"
    ).arg(QString::number(m_currentUser.userId)).arg(QString::number(receiverId));
    
    qDebug() << "执行好友请求插入：" << insertQuery;
    bool success = dbManager.execute(insertQuery);
    if (success) {
        qDebug() << "好友请求插入成功";
        // 发送成功后，通过Redis发布好友请求消息
        QJsonObject message;
        message["type"] = "friend_request";
        message["sender_id"] = m_currentUser.userId;
        message["sender_username"] = m_currentUser.username;
        message["sender_nickname"] = m_currentUser.nickname;
        message["receiver_id"] = receiverId;
        message["created_at"] = QDateTime::currentDateTime().toString(Qt::ISODate);
        
        // 发布到接收者的专属频道
        QString channel = QString("chat:user:%1").arg(receiverId);
        qDebug() << "[Redis] 准备发布好友请求消息到频道：" << channel;
        qDebug() << "[Redis] 消息内容：" << QJsonDocument(message).toJson(QJsonDocument::Compact);
        
        RedisManager& redisManager = RedisManager::getInstance();
        bool publishSuccess = redisManager.publishMessage(channel, message);
        if (publishSuccess) {
            qDebug() << "[Redis成功] 好友请求消息已发布到频道：" << channel;
        } else {
            qDebug() << "[Redis错误] 好友请求消息发布失败：" << redisManager.getLastError();
        }
        return SendFriendRequestResult::SUCCESS;
    } else {
        qDebug() << "好友请求插入失败";
        return SendFriendRequestResult::DATABASE_ERROR;
    }
}

QList<FriendRequest> FriendRequestService::getPendingFriendRequests() {
    QList<FriendRequest> requests;
    
    // 检查用户是否已登录
    if (!m_isLoggedIn || m_currentUser.userId == 0) {
        qDebug() << "获取待处理好友请求失败：用户未登录或用户ID无效";
        return requests;
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    // 检查数据库连接是否正常
    if (!dbManager.isConnected()) {
        qDebug() << "获取待处理好友请求失败：数据库未连接";
        return requests;
    }
    
    QString queryStr = QString(
        "SELECT fr.id, u.id as sender_id, u.username, u.nickname, u.avatar, fr.status, fr.created_at, fr.updated_at "
        "FROM friend_requests fr "
        "JOIN users u ON fr.sender_id = u.id "
        "WHERE fr.receiver_id = %1 AND fr.status = 'pending' "
        "ORDER BY fr.created_at DESC"
    ).arg(QString::number(m_currentUser.userId));
    
    qDebug() << "执行待处理好友请求查询：" << queryStr;
    QSqlQuery query = dbManager.executeQuery(queryStr);
    
    int count = 0;
    while (query.next()) {
        FriendRequest request;
        request.id = query.value("id").toInt();
        
        request.sender.userId = query.value("sender_id").toInt();
        request.sender.username = query.value("username").toString();
        request.sender.nickname = query.value("nickname").toString();
        request.sender.avatar = query.value("avatar").toString();
        
        request.status = FriendRequestStatus::PENDING;
        request.createdAt = query.value("created_at").toDateTime();
        request.updatedAt = query.value("updated_at").toDateTime();
        
        requests.append(request);
        count++;
    }
    
    qDebug() << "获取待处理好友请求成功：共" << count << "条记录";
    return requests;
}

bool FriendRequestService::handleFriendRequest(int requestId, FriendRequestStatus status) {
    // 检查用户是否已登录
    if (!m_isLoggedIn || m_currentUser.userId == 0) {
        qDebug() << "处理好友请求失败：用户未登录或用户ID无效";
        return false;
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    // 检查数据库连接是否正常
    if (!dbManager.isConnected()) {
        qDebug() << "处理好友请求失败：数据库未连接";
        return false;
    }
    
    // 检查请求是否存在且属于当前用户
    QString checkQuery = QString(
        "SELECT sender_id FROM friend_requests WHERE id = %1 AND receiver_id = %2 AND status = 'pending'"
    ).arg(QString::number(requestId)).arg(QString::number(m_currentUser.userId));
    
    qDebug() << "执行好友请求检查：" << checkQuery;
    QSqlQuery checkResult = dbManager.executeQuery(checkQuery);
    if (!checkResult.next()) {
        qDebug() << "处理好友请求失败：请求" << requestId << "不存在、不属于当前用户或不是待处理状态";
        return false; // 请求不存在或不是待处理状态
    }
    
    int senderId = checkResult.value("sender_id").toInt();
    qDebug() << "处理好友请求：发送者ID为" << senderId;
    
    // 开始事务
    if (!dbManager.execute("START TRANSACTION")) {
        qDebug() << "处理好友请求失败：无法开始事务";
        return false;
    }
    
    // 定义状态字符串，用于日志和通知
    QString statusStr;
    
    if (status == FriendRequestStatus::ACCEPTED) {
        // 接受请求：创建双向联系人关系并删除好友请求记录
        statusStr = "accepted";
        qDebug() << "[好友请求] 接受请求，开始创建双向联系人关系并删除请求记录";
        
        // 输出详细的用户信息，便于调试
        qDebug() << "[好友请求] 当前用户信息：ID=" << m_currentUser.userId << ", 用户名=" << m_currentUser.username;
        qDebug() << "[好友请求] 发送者信息：ID=" << senderId;
        
        // 当前用户添加发送者为联系人
        QString insertContact1 = QString(
            "INSERT INTO contacts (user_id, contact_user_id, created_at) VALUES (%1, %2, NOW())"
        ).arg(QString::number(m_currentUser.userId)).arg(QString::number(senderId));
        
        qDebug() << "[好友请求] 执行SQL：" << insertContact1;
        if (!dbManager.execute(insertContact1)) {
            qDebug() << "[好友请求] 处理好友请求失败：无法创建联系人关系（当前用户→发送者）";
            dbManager.execute("ROLLBACK");
            return false;
        }
        qDebug() << "[好友请求] 成功创建联系人关系（当前用户→发送者）";
        
        // 发送者添加当前用户为联系人
        QString insertContact2 = QString(
            "INSERT INTO contacts (user_id, contact_user_id, created_at) VALUES (%1, %2, NOW())"
        ).arg(QString::number(senderId)).arg(QString::number(m_currentUser.userId));
        
        qDebug() << "[好友请求] 执行SQL：" << insertContact2;
        if (!dbManager.execute(insertContact2)) {
            qDebug() << "[好友请求] 处理好友请求失败：无法创建联系人关系（发送者→当前用户）";
            dbManager.execute("ROLLBACK");
            return false;
        }
        qDebug() << "[好友请求] 成功创建联系人关系（发送者→当前用户）";
        
        // 删除好友请求记录
        QString deleteQuery = QString(
            "DELETE FROM friend_requests WHERE id = %1"
        ).arg(QString::number(requestId));
        
        qDebug() << "[好友请求] 执行SQL：" << deleteQuery;
        if (!dbManager.execute(deleteQuery)) {
            qDebug() << "[好友请求] 处理好友请求失败：无法删除好友请求记录";
            dbManager.execute("ROLLBACK");
            return false;
        }
        qDebug() << "[好友请求] 成功删除好友请求记录";
    } else {
        // 拒绝请求：直接删除好友请求
        statusStr = "rejected";
        qDebug() << "处理好友请求：拒绝请求，删除好友请求信息";
        
        QString deleteQuery = QString(
            "DELETE FROM friend_requests WHERE id = %1"
        ).arg(QString::number(requestId));
        
        if (!dbManager.execute(deleteQuery)) {
            qDebug() << "处理好友请求失败：无法删除好友请求信息";
            dbManager.execute("ROLLBACK");
            return false;
        }
    }
    
    // 提交事务
    if (!dbManager.execute("COMMIT")) {
        qDebug() << "处理好友请求失败：无法提交事务";
        dbManager.execute("ROLLBACK");
        return false;
    }
    
    qDebug() << "处理好友请求成功：请求" << requestId << "状态已更新为" << statusStr;
    
    // 发送请求处理结果通知给发送者
    QJsonObject message;
    message["type"] = "friend_request_response";
    message["request_id"] = requestId;
    message["receiver_id"] = m_currentUser.userId;
    message["receiver_username"] = m_currentUser.username;
    message["receiver_nickname"] = m_currentUser.nickname;
    message["status"] = statusStr;
    message["processed_at"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    
    // 添加友好的消息内容
    if (statusStr == "accepted") {
        message["message"] = QString("%1 已同意您的好友请求，你们现在是好友了！").arg(m_currentUser.nickname);
    } else {
        message["message"] = QString("%1 已拒绝您的好友请求。").arg(m_currentUser.nickname);
    }
    
    // 发布到发送者的专属频道
    QString channel = QString("chat:user:%1").arg(senderId);
    qDebug() << "通过Redis发布好友请求处理结果到频道：" << channel;
    qDebug() << "发送的消息内容：" << QJsonDocument(message).toJson(QJsonDocument::Compact);
    
    RedisManager& redisManager = RedisManager::getInstance();
    redisManager.publishMessage(channel, message);
    
    // 输出详细日志
    qDebug() << "[好友请求] 已向发送者" << senderId << "发送" << statusStr << "通知";
    qDebug() << "[好友请求] 通知内容：" << message["message"].toString();
    
    return true;
}

QList<FriendRequest> FriendRequestService::getSentFriendRequests() {
    QList<FriendRequest> requests;
    
    if (!m_isLoggedIn || m_currentUser.userId == 0) {
        return requests;
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    if (!dbManager.isConnected()) {
        return requests;
    }
    
    QString queryStr = QString(
        "SELECT fr.id, u.id as receiver_id, u.username, u.nickname, u.avatar, fr.status, fr.created_at, fr.updated_at "
        "FROM friend_requests fr "
        "JOIN users u ON fr.receiver_id = u.id "
        "WHERE fr.sender_id = %1 "
        "ORDER BY fr.created_at DESC"
    ).arg(m_currentUser.userId);
    
    QSqlQuery query = dbManager.executeQuery(queryStr);
    
    while (query.next()) {
        FriendRequest request;
        request.id = query.value("id").toInt();
        
        request.sender.userId = query.value("receiver_id").toInt();
        request.sender.username = query.value("username").toString();
        request.sender.nickname = query.value("nickname").toString();
        request.sender.avatar = query.value("avatar").toString();
        
        QString statusStr = query.value("status").toString();
        if (statusStr == "pending") {
            request.status = FriendRequestStatus::PENDING;
        } else if (statusStr == "accepted") {
            request.status = FriendRequestStatus::ACCEPTED;
        } else {
            request.status = FriendRequestStatus::REJECTED;
        }
        
        request.createdAt = query.value("created_at").toDateTime();
        request.updatedAt = query.value("updated_at").toDateTime();
        
        requests.append(request);
    }
    
    return requests;
}

bool FriendRequestService::cancelFriendRequest(int requestId) {
    if (!m_isLoggedIn || m_currentUser.userId == 0) {
        return false;
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    if (!dbManager.isConnected()) {
        return false;
    }
    
    // 检查请求是否存在且属于当前用户
    QString checkQuery = QString(
        "SELECT id FROM friend_requests WHERE id = %1 AND sender_id = %2 AND status = 'pending'"
    ).arg(QString::number(requestId)).arg(QString::number(m_currentUser.userId));
    
    QSqlQuery checkResult = dbManager.executeQuery(checkQuery);
    if (!checkResult.next()) {
        return false; // 请求不存在或不是待处理状态
    }
    
    // 删除好友请求
    QString deleteQuery = QString(
        "DELETE FROM friend_requests WHERE id = %1"
    ).arg(QString::number(requestId));
    
    return dbManager.execute(deleteQuery);
}

int FriendRequestService::getPendingFriendRequestCount() {
    if (!m_isLoggedIn || m_currentUser.userId == 0) {
        return 0;
    }
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    
    if (!dbManager.isConnected()) {
        return 0;
    }
    
    QString countQuery = QString(
        "SELECT COUNT(*) FROM friend_requests WHERE receiver_id = %1 AND status = 'pending'"
    ).arg(QString::number(m_currentUser.userId));
    
    QSqlQuery countResult = dbManager.executeQuery(countQuery);
    if (countResult.next()) {
        return countResult.value(0).toInt();
    }
    
    return 0;
}