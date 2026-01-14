#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>
#include <memory>

// 包含UI头文件（由uic工具生成）
namespace Ui {
class LoginWindow;
}

// 包含登录服务接口
#include "services/login_service.h"

// 声明注册窗口类
class RegisterWindow;

// 声明主窗口类
class MainWindow;

/**
 * @brief 登录窗口类
 * 
 * 该类负责显示登录界面，处理用户登录输入，
 * 并与后端登录逻辑进行交互。
 */
class LoginWindow : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针，默认为nullptr
     */
    explicit LoginWindow(QWidget *parent = nullptr);
    
    /**
     * @brief 析构函数
     * 
     * 负责释放UI资源
     */
    ~LoginWindow();

private slots:
    /**
     * @brief 登录按钮点击事件处理
     * 
     * 当用户点击登录按钮或按下回车键时调用
     */
    void on_loginButton_clicked();
    
    /**
     * @brief 取消按钮点击事件处理
     * 
     * 当用户点击取消按钮时调用，关闭登录窗口
     */
    void on_cancelButton_clicked();
    
    /**
     * @brief 注册按钮点击事件处理
     * 
     * 当用户点击注册按钮时调用，打开注册窗口
     */
    void on_registerButton_clicked();
    
    /**
     * @brief 注册成功处理
     * 
     * 当用户注册成功后调用，更新登录窗口状态
     */
    void onRegisterSuccess();

private:
    /**
     * @brief UI对象指针
     * 
     * 由uic工具生成的UI类实例，包含所有UI控件
     */
    Ui::LoginWindow *ui;
    
    /**
     * @brief 登录服务指针
     * 
     * 用于与后端登录逻辑进行交互，实现了UI与后端的分离
     */
    std::unique_ptr<ILoginService> m_loginService;
    
    /**
     * @brief 注册窗口指针
     * 
     * 指向注册窗口的指针，用于管理注册窗口的生命周期
     */
    RegisterWindow *m_registerWindow;
    
    /**
     * @brief 验证用户输入
     * 
     * 检查用户名和密码是否为空，以及格式是否正确
     * @return bool 验证通过返回true，否则返回false
     */
    bool validateInput();
    
    /**
     * @brief 处理登录逻辑
     * 
     * 与后端交互，验证用户名和密码
     * @param username 用户名
     * @param password 密码
     * @return bool 登录成功返回true，否则返回false
     */
    bool login(const QString &username, const QString &password);
    
    /**
     * @brief 根据登录结果显示错误信息
     * 
     * @param result 登录结果
     */
    void showLoginErrorMessage(LoginResult result);
};

#endif // LOGIN_H
