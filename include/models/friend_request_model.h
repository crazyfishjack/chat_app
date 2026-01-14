#ifndef FRIEND_REQUEST_MODEL_H
#define FRIEND_REQUEST_MODEL_H

#include <QDateTime>
#include "user_model.h"

// 好友请求状态枚举
enum class FriendRequestStatus {
    PENDING,
    ACCEPTED,
    REJECTED
};

// 好友请求结构体
struct FriendRequest {
    int id;
    UserInfo sender;
    FriendRequestStatus status;
    QDateTime createdAt;
    QDateTime updatedAt;
};

#endif // FRIEND_REQUEST_MODEL_H