#ifndef MESSAGE_MODEL_H
#define MESSAGE_MODEL_H

#include <QDateTime>
#include <QList>
#include "user_model.h"

// 消息类型枚举
enum class MessageType {
    TEXT,
    EMOJI,
    IMAGE,
    FILE
};

// 消息状态枚举
enum class MessageStatus {
    SENT,
    DELIVERED,
    READ
};

// 消息结构体
struct Message {
    int id;
    int senderId;
    int receiverId;
    QString senderUsername;
    QString receiverUsername;
    QString content;
    MessageType type;
    MessageStatus status;
    QDateTime createdAt;
    QDateTime updatedAt;
    QDateTime timestamp;
    UserInfo sender;
    UserInfo receiver;
};

// 为Message类型声明元类型，以便在信号槽中传递
Q_DECLARE_METATYPE(Message);

#endif // MESSAGE_MODEL_H