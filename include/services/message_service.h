#ifndef MESSAGE_SERVICE_H
#define MESSAGE_SERVICE_H

#include <QList>
#include <memory>
#include "models/message_model.h"
#include "models/user_model.h"

class MessageService {
private:
    MessageService();
    static MessageService* m_instance;
    bool m_isLoggedIn;
    UserInfo m_currentUser;

public:
    static MessageService& getInstance();
    ~MessageService() = default;

    // 设置当前用户
    void setCurrentUser(const UserInfo& user);
    void setLoggedIn(bool loggedIn);

    // 根据用户名发送消息
    bool sendMessage(const QString &receiverUsername, const QString &content, MessageType type);

    // 根据用户ID发送消息
    bool sendMessage(int receiverId, const QString &content, MessageType type);

    // 根据用户名获取消息历史
    QList<Message> getMessageHistory(const QString &contactUsername, int limit, int offset);

    // 根据用户ID获取消息历史
    QList<Message> getMessageHistory(int contactId, int limit, int offset);

    // 更新单条消息状态
    bool updateMessageStatus(int messageId, MessageStatus status);

    // 更新多条消息状态
    bool updateMessagesStatus(const QList<int> &messageIds, MessageStatus status);

    // 获取未读消息列表
    QList<Message> getUnreadMessages();

    // 获取未读消息数量
    int getUnreadMessageCount();
};

#endif // MESSAGE_SERVICE_H