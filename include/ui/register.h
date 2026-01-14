#ifndef REGISTER_H
#define REGISTER_H

#include <QWidget>
#include <memory>

// 包含UI头文件（由uic工具生成）
namespace Ui {
class RegisterWindow;
}

// 包含登录服务接口
#include "services/login_service.h"

/**
 * @brief 注册窗口类
 * 
 * 负责显示注册界面，处理用户注册输入，
 * 并与后端注册逻辑进行交互。
 */
class RegisterWindow : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针，默认为nullptr
     */
    explicit RegisterWindow(QWidget *parent = nullptr);
    
    /**
     * @brief 析构函数
     * 
     * 负责释放UI资源
     */
    ~RegisterWindow();

signals:
    /**
     * @brief 注册成功信号
     * 
     * 当用户注册成功后发出此信号，通知登录窗口
     */
    void registerSuccess();

private slots:
    /**
     * @brief 注册按钮点击事件处理
     * 
     * 当用户点击注册按钮或按下回车键时调用
     */
    void on_registerButton_clicked();
    
    /**
     * @brief 取消按钮点击事件处理
     * 
     * 当用户点击取消按钮时调用，关闭注册窗口
     */
    void on_cancelButton_clicked();

private:
    /**
     * @brief UI对象指针
     * 
     * 由uic工具生成的UI类实例，包含所有UI控件
     */
    Ui::RegisterWindow *ui;
    
    /**
     * @brief 登录服务指针
     * 
     * 用于与后端注册逻辑进行交互，实现了UI与后端的分离
     */
    std::unique_ptr<ILoginService> m_loginService;
    
    /**
     * @brief 验证用户输入
     * 
     * 检查用户名、密码和昵称是否符合要求
     * @return bool 验证通过返回true，否则返回false
     */
    bool validateInput();
    
    /**
     * @brief 根据注册结果显示错误信息
     * 
     * @param result 注册结果
     */
    void showRegisterErrorMessage(RegisterResult result);
};

#endif // REGISTER_H
