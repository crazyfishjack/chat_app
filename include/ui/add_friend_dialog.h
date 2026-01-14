#ifndef ADD_FRIEND_DIALOG_H
#define ADD_FRIEND_DIALOG_H

#include <QDialog>
#include <QListWidget>
#include <memory>
#include <vector>

// 包含登录服务接口
#include "services/login_service.h"

/**
 * @brief 添加好友对话框类
 * 
 * 该类负责显示添加好友的对话框和处理好友请求的对话框，
 * 允许用户输入好友用户名并发送好友请求，以及处理待处理的好友请求。
 */
class AddFriendDialog : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param loginService 登录服务指针
     * @param parent 父窗口指针，默认为nullptr
     */
    explicit AddFriendDialog(std::shared_ptr<ILoginService> loginService, QWidget *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~AddFriendDialog();

private slots:
    /**
     * @brief 发送按钮点击事件处理
     */
    void on_sendButton_clicked();
    
    /**
     * @brief 取消按钮点击事件处理
     */
    void on_cancelButton_clicked();
    
    /**
     * @brief 请求列表项点击事件处理
     * @param item 选中的列表项
     */
    void on_requestList_itemClicked(QListWidgetItem *item);
    
    /**
     * @brief 同意按钮点击事件处理
     */
    void on_acceptButton_clicked();
    
    /**
     * @brief 拒绝按钮点击事件处理
     */
    void on_rejectButton_clicked();
    
    /**
     * @brief 标签页切换事件处理
     * @param index 新的标签页索引
     */
    void on_tabWidget_currentChanged(int index);
    
    /**
     * @brief 公共刷新方法，供外部调用
     */
    void refreshRequests();

signals:
    /**
     * @brief 好友请求发送完成信号
     * @param success 是否发送成功
     * @param message 结果消息
     */
    void requestSent(bool success, const QString &message);
    
    /**
     * @brief 好友请求处理完成信号
     * @param success 是否处理成功
     * @param message 结果消息
     */
    void requestHandled(bool success, const QString &message);

private:
    /**
     * @brief 加载好友请求列表
     */
    void loadFriendRequests();
    
    /**
     * @brief 获取选中的好友请求
     * @return 选中的好友请求
     */
    FriendRequest getSelectedRequest() const;

    /**
     * @brief 登录服务指针
     */
    std::shared_ptr<ILoginService> m_loginService;
    
    /**
     * @brief 好友请求列表
     */
    std::vector<FriendRequest> m_friendRequests;
};

#endif // ADD_FRIEND_DIALOG_H
