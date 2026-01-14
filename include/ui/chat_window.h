#ifndef CHAT_WINDOW_H
#define CHAT_WINDOW_H

#include <QMainWindow>
#include <QListWidgetItem>
#include <memory>
#include <QMutex>

// 包含用户模型头文件
#include "models/user_model.h"
#include "models/message_model.h"

// 前向声明
class ILoginService;
class RedisManager;

namespace Ui {
class ChatWindow;
}

class ChatWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param loginService 登录服务实例
     * @param contactUser 联系人用户信息
     * @param parent 父窗口指针
     */
    explicit ChatWindow(std::unique_ptr<ILoginService> loginService, const UserInfo& contactUser, QWidget *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~ChatWindow();
    
    /**
     * @brief 设置联系人信息
     * @param contactUser 联系人用户信息
     */
    void setContactUser(const UserInfo& contactUser);
    
    /**
     * @brief 获取联系人用户名
     * @return 联系人用户名
     */
    QString getContactUsername() const;
    
    /**
     * @brief 接收消息
     * @param message 消息内容
     */
    void receiveMessage(const Message& message);

signals:
    /**
     * @brief 聊天窗口关闭信号
     * @param username 联系人用户名
     */
    void chatWindowClosed(const QString& username);
    
    /**
     * @brief 消息发送信号
     * @param message 消息内容
     */
    void messageSent(const Message& message);

private slots:
    /**
     * @brief 发送按钮点击事件
     */
    void on_sendButton_clicked();
    
    /**
     * @brief 消息输入框内容变化事件
     */
    void on_messageInputEdit_textChanged();
    
    /**
     * @brief 处理Redis消息
     * @param channel 消息频道
     * @param message 消息内容
     */
    void handleRedisMessage(const QString &channel, const QJsonObject &message);
    
    /**
     * @brief 窗口关闭事件
     * @param event 关闭事件
     */
    void closeEvent(QCloseEvent *event) override;
    
    /**
     * @brief 调整消息输入框高度
     */
    void adjustMessageInputHeight();
    
    /**
     * @brief 加载历史消息
     */
    void loadHistoryMessages();

private:
    /**
     * @brief 初始化UI
     */
    void initUI();
    
    /**
     * @brief 发送消息
     */
    void sendMessage();
    
    /**
     * @brief 添加消息到列表
     * @param message 消息内容
     * @param isSelf 是否是自己发送的消息
     */
    void addMessageToList(const Message& message, bool isSelf);
    
    /**
     * @brief 格式化消息显示
     * @param message 消息内容
     * @return 格式化后的消息字符串
     */
    QString formatMessage(const Message& message) const;
    
    /**
     * @brief 获取当前时间字符串
     * @return 当前时间字符串
     */
    QString getCurrentTime() const;
    
    /**
     * @brief 初始化Redis连接
     */
    void initRedis();
    
    /**
     * @brief 计算消息输入框合适高度
     * @return 合适高度
     */
    int calculateInputHeight();
    
    /**
     * @brief 获取聊天频道名称
     * @param username1 用户名1
     * @param username2 用户名2
     * @return 频道名称
     */
    QString getChatChannel(const QString& username1, const QString& username2) const;

    Ui::ChatWindow *ui;
    std::unique_ptr<ILoginService> m_loginService;
    UserInfo m_contactUser;
    UserInfo m_currentUser;
    RedisManager* m_redisManager;
    QString m_chatChannel;
    
    // 消息列表互斥锁，用于线程安全地更新消息列表
    mutable QMutex m_messageMutex;
    
    // 最大输入高度
    static const int MAX_INPUT_HEIGHT;
    
    // 最小输入高度
    static const int MIN_INPUT_HEIGHT;
};

#endif // CHAT_WINDOW_H