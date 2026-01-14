#ifndef LOGIN_SERVICE_H
#define LOGIN_SERVICE_H

#include <QString>
#include <QList>
#include <memory>

// 引用模型文件
#include "models/user_model.h"
#include "models/friend_request_model.h"
#include "models/message_model.h"

// 引用服务文件
#include "services/friend_request_service.h"
#include "services/message_service.h"

class ILoginService {
public:
    virtual ~ILoginService() = default;
    
    virtual LoginResult login(const QString &username, const QString &password, UserInfo &userInfo) = 0;
    
    virtual RegisterResult registerUser(const QString &username, const QString &password, const QString &nickname) = 0;
    
    virtual bool isUsernameExists(const QString &username) = 0;
    
    virtual bool logout() = 0;
    
    virtual bool isLoggedIn() const = 0;
    
    virtual UserInfo getCurrentUser() const = 0;
    
    virtual bool updateCurrentUser(const UserInfo& userInfo) = 0;
    
    // 联系人相关方法
    enum class AddContactResult {
        SUCCESS,
        USER_NOT_FOUND,
        ALREADY_CONTACT,
        INVALID_USERNAME,
        NETWORK_ERROR,
        SERVER_ERROR,
        UNKNOWN_ERROR
    };
    
    virtual QList<UserInfo> getContactList() = 0;
    
    virtual QList<UserInfo> searchUsers(const QString &keyword) = 0;
    
    virtual AddContactResult addContact(const QString &username) = 0;
    
    virtual bool removeContact(const QString &username) = 0;
    
    // 好友请求相关方法
    enum class SendFriendRequestResult {
        SUCCESS,
        USER_NOT_FOUND,
        ALREADY_CONTACT,
        ALREADY_REQUESTED,
        CANNOT_ADD_SELF,
        INVALID_USERNAME,
        NOT_LOGGED_IN,
        DATABASE_ERROR,
        REDIS_ERROR,
        UNKNOWN_ERROR
    };
    
    virtual SendFriendRequestResult sendFriendRequest(const QString &username) = 0;
    
    virtual QList<FriendRequest> getPendingFriendRequests() = 0;
    
    virtual bool handleFriendRequest(int requestId, FriendRequestStatus status) = 0;
    
    virtual QList<FriendRequest> getSentFriendRequests() = 0;
    
    virtual bool cancelFriendRequest(int requestId) = 0;
    
    virtual int getPendingFriendRequestCount() = 0;
    
    // 消息相关方法
    virtual bool sendMessage(const QString &receiverUsername, const QString &content, MessageType type = MessageType::TEXT) = 0;
    
    virtual bool sendMessage(int receiverId, const QString &content, MessageType type = MessageType::TEXT) = 0;
    
    virtual QList<Message> getMessageHistory(const QString &contactUsername, int limit = 50, int offset = 0) = 0;
    
    virtual QList<Message> getMessageHistory(int contactId, int limit = 50, int offset = 0) = 0;
    
    virtual bool updateMessageStatus(int messageId, MessageStatus status) = 0;
    
    virtual bool updateMessagesStatus(const QList<int> &messageIds, MessageStatus status) = 0;
    
    virtual QList<Message> getUnreadMessages() = 0;
    
    virtual int getUnreadMessageCount() = 0;
};

class LoginServiceFactory {
public:
    static std::unique_ptr<ILoginService> createLoginService();
};

#endif // LOGIN_SERVICE_H
