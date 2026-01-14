#include "services/login_service.h"
#include <QThread>
#include <QCryptographicHash>
#include <QDateTime>
#include "services/database_manager.h"

class DatabaseLoginService : public ILoginService {
public:
    // 获取单例实例
    static DatabaseLoginService& getInstance() {
        static DatabaseLoginService instance;
        return instance;
    }
    
    // 禁止外部创建实例
    DatabaseLoginService(const DatabaseLoginService&) = delete;
    DatabaseLoginService& operator=(const DatabaseLoginService&) = delete;
    
    LoginResult login(const QString &username, const QString &password, UserInfo &userInfo) override {
        DatabaseManager& dbManager = DatabaseManager::getInstance();
        
        if (!dbManager.isConnected()) {
            return LoginResult::SERVER_ERROR;
        }
        
        QString encryptedPassword = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex();
        
        QString queryStr = QString("SELECT id, username, nickname, avatar FROM users WHERE username = '%1' AND password = '%2' AND status = 1")
                          .arg(username).arg(encryptedPassword);
        
        QSqlQuery query = dbManager.executeQuery(queryStr);
        
        if (!query.next()) {
            return LoginResult::INVALID_CREDENTIALS;
        }
        
        m_currentUser.userId = query.value("id").toInt();
        m_currentUser.username = query.value("username").toString();
        m_currentUser.nickname = query.value("nickname").toString();
        m_currentUser.avatar = query.value("avatar").toString();
        
        QString updateQuery = QString("UPDATE users SET last_login_at = NOW() WHERE id = %1")
                              .arg(m_currentUser.userId);
        dbManager.execute(updateQuery);
        
        m_isLoggedIn = true;
        
        userInfo = m_currentUser;
        
        // 设置当前用户到其他服务
        FriendRequestService::getInstance().setCurrentUser(m_currentUser);
        FriendRequestService::getInstance().setLoggedIn(true);
        MessageService::getInstance().setCurrentUser(m_currentUser);
        MessageService::getInstance().setLoggedIn(true);
        
        return LoginResult::SUCCESS;
    }
    
    bool logout() override {
        m_isLoggedIn = false;
        
        m_currentUser.userId = 0;
        m_currentUser.username = "";
        m_currentUser.nickname = "";
        m_currentUser.avatar = "";
        m_currentUser.token = "";
        
        // 重置其他服务的当前用户
        FriendRequestService::getInstance().setLoggedIn(false);
        MessageService::getInstance().setLoggedIn(false);
        
        return true;
    }
    
    bool isLoggedIn() const override {
        return m_isLoggedIn;
    }
    
    UserInfo getCurrentUser() const override {
        // 如果已经登录，从数据库获取最新用户信息
        if (m_isLoggedIn && m_currentUser.userId > 0) {
            DatabaseManager& dbManager = DatabaseManager::getInstance();
            if (dbManager.isConnected()) {
                // 重新查询数据库获取最新信息
                QString queryStr = QString("SELECT id, username, nickname, avatar FROM users WHERE id = %1 AND status = 1")
                                  .arg(m_currentUser.userId);
                QSqlQuery query = dbManager.executeQuery(queryStr);
                if (query.next()) {
                    // 更新缓存的用户信息
                    // 创建临时用户信息对象，不修改原对象
                    UserInfo updatedUser;
                    updatedUser.userId = query.value("id").toInt();
                    updatedUser.username = query.value("username").toString();
                    updatedUser.nickname = query.value("nickname").toString();
                    updatedUser.avatar = query.value("avatar").toString();
                    return updatedUser;
                }
            }
        }
        // 如果未登录或查询失败，返回缓存的用户信息
        return m_currentUser;
    }
    
    RegisterResult registerUser(const QString &username, const QString &password, const QString &nickname) override {
        DatabaseManager& dbManager = DatabaseManager::getInstance();
        
        if (!dbManager.isConnected()) {
            return RegisterResult::SERVER_ERROR;
        }
        
        if (username.length() < 3 || username.length() > 20) {
            return RegisterResult::INVALID_USERNAME;
        }
        
        if (password.length() < 6 || password.length() > 20) {
            return RegisterResult::INVALID_PASSWORD;
        }
        
        if (nickname.length() < 2 || nickname.length() > 30) {
            return RegisterResult::INVALID_NICKNAME;
        }
        
        if (isUsernameExists(username)) {
            return RegisterResult::USERNAME_EXISTS;
        }
        
        QString encryptedPassword = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex();
        
        QString insertQuery = QString(
            "INSERT INTO users (username, password, nickname) VALUES ('%1', '%2', '%3')"
        ).arg(username, encryptedPassword, nickname);
        
        if (dbManager.execute(insertQuery)) {
            return RegisterResult::SUCCESS;
        } else {
            return RegisterResult::SERVER_ERROR;
        }
    }
    
    bool isUsernameExists(const QString &username) override {
        DatabaseManager& dbManager = DatabaseManager::getInstance();
        
        if (!dbManager.isConnected()) {
            return false;
        }
        
        QString queryStr = QString("SELECT id FROM users WHERE username = '%1'").arg(username);
        
        QSqlQuery query = dbManager.executeQuery(queryStr);
        
        return query.next();
    }
    
    QList<UserInfo> getContactList() override {
        QList<UserInfo> contacts;
        
        if (!m_isLoggedIn || m_currentUser.userId == 0) {
            return contacts;
        }
        
        DatabaseManager& dbManager = DatabaseManager::getInstance();
        
        if (!dbManager.isConnected()) {
            return contacts;
        }
        
        QString queryStr = QString(
            "SELECT u.id, u.username, u.nickname, u.avatar "
            "FROM users u "
            "INNER JOIN contacts c ON u.id = c.contact_user_id "
            "WHERE c.user_id = %1 "
            "ORDER BY c.created_at DESC"
        ).arg(QString::number(m_currentUser.userId));
        
        QSqlQuery query = dbManager.executeQuery(queryStr);
        
        while (query.next()) {
            UserInfo info;
            info.userId = query.value("id").toInt();
            info.username = query.value("username").toString();
            info.nickname = query.value("nickname").toString();
            info.avatar = query.value("avatar").toString();
            contacts.append(info);
        }
        
        return contacts;
    }
    
    QList<UserInfo> searchUsers(const QString &keyword) override {
        QList<UserInfo> users;
        
        if (!m_isLoggedIn || m_currentUser.userId == 0) {
            return users;
        }
        
        if (keyword.trimmed().isEmpty()) {
            return users;
        }
        
        DatabaseManager& dbManager = DatabaseManager::getInstance();
        
        if (!dbManager.isConnected()) {
            return users;
        }
        
        QString searchPattern = QString("%%1%").arg(keyword);
        
        QString queryStr = QString(
            "SELECT id, username, nickname, avatar "
            "FROM users "
            "WHERE (username LIKE '%1' OR nickname LIKE '%1') "
            "AND id != %2 "
            "AND status = 1 "
            "LIMIT 20"
        ).arg(searchPattern).arg(QString::number(m_currentUser.userId));
        
        QSqlQuery query = dbManager.executeQuery(queryStr);
        
        while (query.next()) {
            UserInfo info;
            info.userId = query.value("id").toInt();
            info.username = query.value("username").toString();
            info.nickname = query.value("nickname").toString();
            info.avatar = query.value("avatar").toString();
            users.append(info);
        }
        
        return users;
    }
    
    AddContactResult addContact(const QString &username) override {
        if (!m_isLoggedIn || m_currentUser.userId == 0) {
            return AddContactResult::UNKNOWN_ERROR;
        }
        
        if (username.trimmed().isEmpty()) {
            return AddContactResult::INVALID_USERNAME;
        }
        
        DatabaseManager& dbManager = DatabaseManager::getInstance();
        
        if (!dbManager.isConnected()) {
            return AddContactResult::SERVER_ERROR;
        }
        
        QString queryStr = QString("SELECT id, nickname, avatar FROM users WHERE username = '%1' AND status = 1").arg(username);
        QSqlQuery query = dbManager.executeQuery(queryStr);
        
        if (!query.next()) {
            return AddContactResult::USER_NOT_FOUND;
        }
        
        int contactUserId = query.value("id").toInt();
        
        if (contactUserId == m_currentUser.userId) {
            return AddContactResult::INVALID_USERNAME;
        }
        
        QString checkQuery = QString(
            "SELECT id FROM contacts WHERE user_id = %1 AND contact_user_id = %2"
        ).arg(m_currentUser.userId, contactUserId);
        
        QSqlQuery checkResult = dbManager.executeQuery(checkQuery);
        
        if (checkResult.next()) {
            return AddContactResult::ALREADY_CONTACT;
        }
        
        QString insertQuery = QString(
            "INSERT INTO contacts (user_id, contact_user_id, created_at) VALUES (%1, %2, NOW())"
        ).arg(QString::number(m_currentUser.userId)).arg(QString::number(contactUserId));
        
        if (dbManager.execute(insertQuery)) {
            return AddContactResult::SUCCESS;
        } else {
            return AddContactResult::SERVER_ERROR;
        }
    }
    
    bool removeContact(const QString &username) override {
        if (!m_isLoggedIn || m_currentUser.userId == 0) {
            return false;
        }
        
        DatabaseManager& dbManager = DatabaseManager::getInstance();
        
        if (!dbManager.isConnected()) {
            return false;
        }
        
        QString queryStr = QString("SELECT id FROM users WHERE username = '%1'").arg(username);
        QSqlQuery query = dbManager.executeQuery(queryStr);
        
        if (!query.next()) {
            return false;
        }
        
        int contactUserId = query.value("id").toInt();
        
        // 开始事务
        if (!dbManager.execute("START TRANSACTION")) {
            return false;
        }
        
        // 删除当前用户的联系人关系
        QString deleteQuery1 = QString(
            "DELETE FROM contacts WHERE user_id = %1 AND contact_user_id = %2"
        ).arg(QString::number(m_currentUser.userId)).arg(QString::number(contactUserId));
        
        if (!dbManager.execute(deleteQuery1)) {
            dbManager.execute("ROLLBACK");
            return false;
        }
        
        // 删除对方的联系人关系
        QString deleteQuery2 = QString(
            "DELETE FROM contacts WHERE user_id = %1 AND contact_user_id = %2"
        ).arg(QString::number(contactUserId)).arg(QString::number(m_currentUser.userId));
        
        if (!dbManager.execute(deleteQuery2)) {
            dbManager.execute("ROLLBACK");
            return false;
        }
        
        // 提交事务
        if (!dbManager.execute("COMMIT")) {
            dbManager.execute("ROLLBACK");
            return false;
        }
        
        return true;
    }
    
    // 发送好友请求
    SendFriendRequestResult sendFriendRequest(const QString &username) override {
        auto result = FriendRequestService::getInstance().sendFriendRequest(username);
        // 将FriendRequestService::SendFriendRequestResult转换为ILoginService::SendFriendRequestResult
        return static_cast<SendFriendRequestResult>(static_cast<int>(result));
    }
    
    // 获取待处理的好友请求列表
    QList<FriendRequest> getPendingFriendRequests() override {
        return FriendRequestService::getInstance().getPendingFriendRequests();
    }
    
    // 处理好友请求
    bool handleFriendRequest(int requestId, FriendRequestStatus status) override {
        return FriendRequestService::getInstance().handleFriendRequest(requestId, status);
    }
    
    // 获取发送的好友请求列表
    QList<FriendRequest> getSentFriendRequests() override {
        return FriendRequestService::getInstance().getSentFriendRequests();
    }
    
    // 取消好友请求
    bool cancelFriendRequest(int requestId) override {
        return FriendRequestService::getInstance().cancelFriendRequest(requestId);
    }
    
    // 获取待处理的好友请求数量
    int getPendingFriendRequestCount() override {
        return FriendRequestService::getInstance().getPendingFriendRequestCount();
    }
    
    // 发送消息
    bool sendMessage(const QString &receiverUsername, const QString &content, MessageType type) override {
        return MessageService::getInstance().sendMessage(receiverUsername, content, type);
    }
    
    // 发送消息
    bool sendMessage(int receiverId, const QString &content, MessageType type) override {
        return MessageService::getInstance().sendMessage(receiverId, content, type);
    }
    
    // 获取消息历史
    QList<Message> getMessageHistory(const QString &contactUsername, int limit, int offset) override {
        return MessageService::getInstance().getMessageHistory(contactUsername, limit, offset);
    }
    
    // 获取消息历史
    QList<Message> getMessageHistory(int contactId, int limit, int offset) override {
        return MessageService::getInstance().getMessageHistory(contactId, limit, offset);
    }
    
    // 更新单条消息状态
    bool updateMessageStatus(int messageId, MessageStatus status) override {
        return MessageService::getInstance().updateMessageStatus(messageId, status);
    }
    
    // 更新多条消息状态
    bool updateMessagesStatus(const QList<int> &messageIds, MessageStatus status) override {
        return MessageService::getInstance().updateMessagesStatus(messageIds, status);
    }
    
    // 获取未读消息列表
    QList<Message> getUnreadMessages() override {
        return MessageService::getInstance().getUnreadMessages();
    }
    
    // 获取未读消息数量
    int getUnreadMessageCount() override {
        return MessageService::getInstance().getUnreadMessageCount();
    }
    
    bool updateCurrentUser(const UserInfo& userInfo) override {
        if (!m_isLoggedIn) {
            qDebug() << "[登录服务] 用户未登录，无法更新当前用户信息";
            return false;
        }
        
        qDebug() << "[登录服务] 开始更新当前用户信息: 用户ID=" << userInfo.userId << ", 用户名=" << userInfo.username << ", 昵称=" << userInfo.nickname;
        
        // 更新缓存的用户信息
        m_currentUser = userInfo;
        qDebug() << "[登录服务] 缓存用户信息更新成功";
        
        // 同步更新其他服务的当前用户
        qDebug() << "[登录服务] 同步更新其他服务的当前用户";
        FriendRequestService::getInstance().setCurrentUser(m_currentUser);
        MessageService::getInstance().setCurrentUser(m_currentUser);
        
        qDebug() << "[登录服务] 当前用户信息更新完成";
        return true;
    }
    
private:
    // 私有构造函数，实现单例模式
    DatabaseLoginService() : m_isLoggedIn(false) {
        DatabaseManager& dbManager = DatabaseManager::getInstance();
        
        bool success = dbManager.initialize("127.0.0.1", 3306, "chat_app", "chat_app", "12345678");
        
        if (success) {
            qDebug() << "Database login service initialized successfully.";
        } else {
            qDebug() << "Failed to initialize database login service.";
        }
        
        m_currentUser.userId = 0;
        m_currentUser.username = "";
        m_currentUser.nickname = "";
        m_currentUser.avatar = "";
        m_currentUser.token = "";
    }
    
    bool m_isLoggedIn;
    UserInfo m_currentUser;
};

// 代理类，用于包装单例实例，允许返回普通的unique_ptr
class DelegateLoginService : public ILoginService {
public:
    DelegateLoginService() : m_delegate(DatabaseLoginService::getInstance()) {}
    
    LoginResult login(const QString &username, const QString &password, UserInfo &userInfo) override {
        return m_delegate.login(username, password, userInfo);
    }
    
    RegisterResult registerUser(const QString &username, const QString &password, const QString &nickname) override {
        return m_delegate.registerUser(username, password, nickname);
    }
    
    bool isUsernameExists(const QString &username) override {
        return m_delegate.isUsernameExists(username);
    }
    
    bool logout() override {
        return m_delegate.logout();
    }
    
    bool isLoggedIn() const override {
        return m_delegate.isLoggedIn();
    }
    
    UserInfo getCurrentUser() const override {
        return m_delegate.getCurrentUser();
    }
    
    QList<UserInfo> getContactList() override {
        return m_delegate.getContactList();
    }
    
    QList<UserInfo> searchUsers(const QString &keyword) override {
        return m_delegate.searchUsers(keyword);
    }
    
    AddContactResult addContact(const QString &username) override {
        return m_delegate.addContact(username);
    }
    
    bool removeContact(const QString &username) override {
        return m_delegate.removeContact(username);
    }
    
    SendFriendRequestResult sendFriendRequest(const QString &username) override {
        return m_delegate.sendFriendRequest(username);
    }
    
    QList<FriendRequest> getPendingFriendRequests() override {
        return m_delegate.getPendingFriendRequests();
    }
    
    bool handleFriendRequest(int requestId, FriendRequestStatus status) override {
        return m_delegate.handleFriendRequest(requestId, status);
    }
    
    QList<FriendRequest> getSentFriendRequests() override {
        return m_delegate.getSentFriendRequests();
    }
    
    bool cancelFriendRequest(int requestId) override {
        return m_delegate.cancelFriendRequest(requestId);
    }
    
    int getPendingFriendRequestCount() override {
        return m_delegate.getPendingFriendRequestCount();
    }
    
    bool sendMessage(const QString &receiverUsername, const QString &content, MessageType type) override {
        return m_delegate.sendMessage(receiverUsername, content, type);
    }
    
    bool sendMessage(int receiverId, const QString &content, MessageType type) override {
        return m_delegate.sendMessage(receiverId, content, type);
    }
    
    QList<Message> getMessageHistory(const QString &contactUsername, int limit, int offset) override {
        return m_delegate.getMessageHistory(contactUsername, limit, offset);
    }
    
    QList<Message> getMessageHistory(int contactId, int limit, int offset) override {
        return m_delegate.getMessageHistory(contactId, limit, offset);
    }
    
    bool updateMessageStatus(int messageId, MessageStatus status) override {
        return m_delegate.updateMessageStatus(messageId, status);
    }
    
    bool updateMessagesStatus(const QList<int> &messageIds, MessageStatus status) override {
        return m_delegate.updateMessagesStatus(messageIds, status);
    }
    
    QList<Message> getUnreadMessages() override {
        return m_delegate.getUnreadMessages();
    }
    
    int getUnreadMessageCount() override {
        return m_delegate.getUnreadMessageCount();
    }
    
    bool updateCurrentUser(const UserInfo& userInfo) override {
        return m_delegate.updateCurrentUser(userInfo);
    }
    
private:
    DatabaseLoginService& m_delegate;
};

std::unique_ptr<ILoginService> LoginServiceFactory::createLoginService() {
    // 返回代理类的实例，这样就可以使用普通的unique_ptr
    return std::make_unique<DelegateLoginService>();
}
