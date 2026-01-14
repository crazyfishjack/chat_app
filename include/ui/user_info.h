#ifndef USER_INFO_H
#define USER_INFO_H

#include <QDialog>
#include "models/user_model.h"

namespace Ui {
class UserInfoWindow;
}

class UserInfoWindow : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief 获取单例实例
     * @return 用户信息窗口单例指针
     */
    static UserInfoWindow* getInstance(QWidget *parent = nullptr);
    
    /**
     * @brief 显示窗口，刷新用户信息
     */
    void showWindow();
    
    /**
     * @brief 禁止拷贝构造
     */
    UserInfoWindow(const UserInfoWindow&) = delete;
    
    /**
     * @brief 禁止赋值操作
     */
    UserInfoWindow& operator=(const UserInfoWindow&) = delete;
    
    /**
     * @brief 析构函数
     */
    ~UserInfoWindow() override;

signals:
    /**
     * @brief 用户信息更新信号
     * @param userInfo 更新后的用户信息
     */
    void userInfoUpdated(const UserInfo& userInfo);

private slots:
    /**
     * @brief 处理修改头像按钮点击事件
     */
    void on_changeAvatarButton_clicked();
    
    /**
     * @brief 处理保存按钮点击事件
     */
    void on_saveButton_clicked();
    
    /**
     * @brief 处理窗口关闭事件
     * @param event 关闭事件
     */
    void closeEvent(QCloseEvent *event) override;

private:
    /**
     * @brief 私有构造函数，实现单例模式
     * @param parent 父窗口指针
     */
    explicit UserInfoWindow(QWidget *parent = nullptr);
    
    /**
     * @brief 初始化用户信息
     */
    void initUserInfo();
    
    /**
     * @brief 显示状态信息
     * @param message 状态信息
     * @param isError 是否为错误信息
     */
    void showStatus(const QString &message, bool isError = false);
    
    /**
     * @brief 验证用户输入
     * @return 验证是否通过
     */
    bool validateInput();
    
    /**
     * @brief 更新用户信息到数据库
     * @return 更新是否成功
     */
    bool updateUserInfo();
    
    /**
     * @brief 更新头像
     * @param avatarPath 头像文件路径
     * @return 更新是否成功
     */
    bool updateAvatar(const QString &avatarPath);
    
    /**
     * @brief 修改密码
     * @param oldPassword 旧密码
     * @param newPassword 新密码
     * @return 修改是否成功
     */
    bool changePassword(const QString &oldPassword, const QString &newPassword);

    Ui::UserInfoWindow *ui;
    
    static UserInfoWindow* m_instance; ///< 单例实例指针
    UserInfo m_currentUser; ///< 当前用户信息
    QString m_avatarPath; ///< 头像文件路径
};

#endif // USER_INFO_H