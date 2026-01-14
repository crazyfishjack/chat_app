#ifndef FRIEND_REQUEST_SERVICE_H
#define FRIEND_REQUEST_SERVICE_H

#include <QList>
#include <memory>
#include "models/friend_request_model.h"
#include "models/user_model.h"

class FriendRequestService {
private:
    FriendRequestService();
    static FriendRequestService* m_instance;
    bool m_isLoggedIn;
    UserInfo m_currentUser;

public:
    static FriendRequestService& getInstance();
    ~FriendRequestService() = default;

    // 发送好友请求结果枚举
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

    // 设置当前用户
    void setCurrentUser(const UserInfo& user);
    void setLoggedIn(bool loggedIn);

    // 发送好友请求
    SendFriendRequestResult sendFriendRequest(const QString &username);

    // 获取待处理的好友请求列表
    QList<FriendRequest> getPendingFriendRequests();

    // 处理好友请求
    bool handleFriendRequest(int requestId, FriendRequestStatus status);

    // 获取发送的好友请求列表
    QList<FriendRequest> getSentFriendRequests();

    // 取消好友请求
    bool cancelFriendRequest(int requestId);

    // 获取待处理的好友请求数量
    int getPendingFriendRequestCount();
};

#endif // FRIEND_REQUEST_SERVICE_H