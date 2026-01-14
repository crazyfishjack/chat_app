#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QListWidgetItem>
#include <memory>
#include <QTimer>

// 包含用户模型头文件
#include "models/user_model.h"
// 包含消息模型头文件
#include "models/message_model.h"

// 包含线程池管理类头文件
#include "utils/thread_pool_manager.h"



namespace Ui {
class MainWindow;
}

class ILoginService;
class RedisManager;
class AddFriendDialog;
class ChatWindow;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(std::unique_ptr<ILoginService> loginService, const QString &username = QString(), QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addFriendButton_clicked();
    void on_avatarButton_clicked();
    void on_avatarButton_doubleClicked();
    
    /**
     * @brief 处理联系人列表项点击事件
     */
    void onContactListItemClicked(QListWidgetItem *item);
    
    /**
     * @brief 处理Redis消息的槽函数
     */
    void handleRedisMessage(const QString &channel, const QJsonObject &message);
    
    /**
     * @brief 处理好友请求刷新的槽函数
     */
    void refreshFriendRequests();
    
    /**
     * @brief 处理用户信息更新的槽函数
     * @param userInfo 更新后的用户信息
     */
    void onUserInfoUpdated(const UserInfo& userInfo);
    
    /**
     * @brief 处理聊天窗口关闭事件
     * @param username 联系人用户名
     */
    void onChatWindowClosed(const QString& username);
    
    /**
     * @brief 处理消息发送事件
     * @param message 发送的消息
     */
    void onMessageSent(const Message& message);



private:
    void initUI();
    void loadMessageList();
    void loadContactList();
    void showUserManagement();
    void updateFriendRequestCount();
    void initRedis();
    
    /**
     * @brief 打开或切换到聊天窗口
     * @param contactUser 联系人用户信息
     */
    void openChatWindow(const UserInfo& contactUser);
    
    /**
     * @brief 处理接收到的消息
     * @param message 接收到的消息
     */
    void handleReceivedMessage(const Message& message);
    
    /**
     * @brief 更新消息列表，显示最新消息并将其变红置顶
     * @param message 收到的新消息
     */
    void updateMessageList(const Message& message);
    
    // 当前用户ID
    int m_currentUserId;

    Ui::MainWindow *ui;
    QString m_currentUsername;
    std::unique_ptr<ILoginService> m_loginService;
    
    /**
     * @brief Redis管理器指针
     */
    RedisManager* m_redisManager;
    
    /**
     * @brief 添加好友对话框实例，用于实时刷新
     */
    AddFriendDialog *m_addFriendDialog;
    
    /**
     * @brief 聊天窗口映射表，键为联系人用户名，值为聊天窗口指针
     */
    QHash<QString, ChatWindow*> m_chatWindows;
    

}; 

#endif // MAIN_WINDOW_H