#include "ui/login.h"
// 包含由uic生成的UI头文件
#include "ui_login.h"
// 包含登录服务工厂
#include "services/login_service.h"
// 包含注册窗口头文件
#include "ui/register.h"
// 包含主窗口头文件
#include "ui/main_window.h"
// 包含QDebug头文件
#include <QDebug>

/**
 * @brief LoginWindow构造函数
 * 
 * 初始化UI组件，设置窗口属性，并连接信号和槽
 * @param parent 父窗口指针
 */
LoginWindow::LoginWindow(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoginWindow),
    m_registerWindow(nullptr)
{
    // 设置窗口为固定大小，防止用户调整窗口大小
    setFixedSize(400, 300);
    
    // 初始化UI组件
    ui->setupUi(this);
    
    // 初始化登录服务
    m_loginService = LoginServiceFactory::createLoginService();
    
    // 设置焦点到用户名输入框
    ui->usernameLineEdit->setFocus();
    
    // 清除状态标签
    ui->statusLabel->clear();
}

/**
 * @brief LoginWindow析构函数
 * 
 * 释放UI资源，包括注册窗口
 */
LoginWindow::~LoginWindow()
{
    // 释放注册窗口资源
    if (m_registerWindow) {
        delete m_registerWindow;
        m_registerWindow = nullptr;
    }
    
    // 释放UI资源
    delete ui;
}

/**
 * @brief 处理登录按钮点击事件
 * 
 * 1. 验证用户输入
 * 2. 调用登录逻辑
 * 3. 处理登录结果
 */
void LoginWindow::on_loginButton_clicked()
{
    // 清除之前的状态信息
    ui->statusLabel->clear();
    
    // 验证用户输入
    if (!validateInput()) {
        return;
    }
    
    // 获取用户名和密码
    QString username = ui->usernameLineEdit->text().trimmed();
    QString password = ui->passwordLineEdit->text();
    
    // 调用登录服务进行登录
    UserInfo userInfo;
    LoginResult result = m_loginService->login(username, password, userInfo);
    
    if (result == LoginResult::SUCCESS) {
        qDebug() << "[登录] 登录成功，准备创建主窗口";
        
        // 登录成功，创建并显示主窗口
        MainWindow *mainWindow = new MainWindow(std::move(m_loginService), username);
        qDebug() << "[登录] 主窗口创建成功，准备显示";
        
        mainWindow->show();
        qDebug() << "[登录] 主窗口已显示";
        
        // 关闭登录窗口
        close();
        qDebug() << "[登录] 登录窗口已关闭";
    } else {
        // 登录失败，显示错误信息
        showLoginErrorMessage(result);
        // 清空密码输入框
        ui->passwordLineEdit->clear();
        // 重新设置焦点到用户名输入框
        ui->usernameLineEdit->setFocus();
    }
}

/**
 * @brief 处理取消按钮点击事件
 * 
 * 关闭登录窗口，退出应用程序
 */
void LoginWindow::on_cancelButton_clicked()
{
    // 关闭登录窗口
    close();
}

/**
 * @brief 处理注册按钮点击事件
 * 
 * 打开注册窗口，允许用户注册新账号
 */
void LoginWindow::on_registerButton_clicked()
{
    // 如果注册窗口已存在且可见，直接显示
    if (m_registerWindow && m_registerWindow->isVisible()) {
        m_registerWindow->raise();
        m_registerWindow->activateWindow();
        return;
    }
    
    // 如果注册窗口存在但已关闭，重新创建
    if (m_registerWindow) {
        delete m_registerWindow;
        m_registerWindow = nullptr;
    }
    
    // 创建新的注册窗口（不设置父窗口，使其成为独立窗口）
    m_registerWindow = new RegisterWindow();
    
    // 连接注册成功信号
    connect(m_registerWindow, &RegisterWindow::registerSuccess, this, &LoginWindow::onRegisterSuccess);
    
    // 连接注册窗口关闭信号
    connect(m_registerWindow, &RegisterWindow::destroyed, this, [this]() {
        m_registerWindow = nullptr;
    });
    
    // 显示注册窗口
    m_registerWindow->show();
    
    // 隐藏登录窗口
    this->hide();
}

/**
 * @brief 处理注册成功事件
 * 
 * 当用户注册成功后，更新登录窗口状态
 */
void LoginWindow::onRegisterSuccess()
{
    // 显示登录窗口
    this->show();
    
    // 清除输入框
    ui->usernameLineEdit->clear();
    ui->passwordLineEdit->clear();
    
    // 设置焦点到用户名输入框
    ui->usernameLineEdit->setFocus();
    
    // 显示注册成功提示
    ui->statusLabel->setStyleSheet("color: #28a745; font-size: 12px;");
    ui->statusLabel->setText("注册成功！请使用新账号登录。");
}

/**
 * @brief 验证用户输入
 * 
 * 检查用户名和密码是否为空
 * @return bool 验证通过返回true，否则返回false
 */
bool LoginWindow::validateInput()
{
    // 检查用户名是否为空
    if (ui->usernameLineEdit->text().trimmed().isEmpty()) {
        ui->statusLabel->setText("用户名不能为空");
        ui->usernameLineEdit->setFocus();
        return false;
    }
    
    // 检查密码是否为空
    if (ui->passwordLineEdit->text().isEmpty()) {
        ui->statusLabel->setText("密码不能为空");
        ui->passwordLineEdit->setFocus();
        return false;
    }
    
    // 检查用户名长度（示例：3-20个字符）
    QString username = ui->usernameLineEdit->text().trimmed();
    if (username.length() < 3 || username.length() > 20) {
        ui->statusLabel->setText("用户名长度必须在3-20个字符之间");
        ui->usernameLineEdit->setFocus();
        return false;
    }
    
    // 检查密码长度（示例：6-20个字符）
    QString password = ui->passwordLineEdit->text();
    if (password.length() < 6 || password.length() > 20) {
        ui->statusLabel->setText("密码长度必须在6-20个字符之间");
        ui->passwordLineEdit->setFocus();
        return false;
    }
    
    return true;
}

/**
 * @brief 根据登录结果显示错误信息
 * 
 * @param result 登录结果
 */
void LoginWindow::showLoginErrorMessage(LoginResult result)
{
    switch (result) {
        case LoginResult::INVALID_CREDENTIALS:
            ui->statusLabel->setText("用户名或密码无效");
            break;
        case LoginResult::USER_NOT_FOUND:
            ui->statusLabel->setText("用户不存在");
            break;
        case LoginResult::PASSWORD_INCORRECT:
            ui->statusLabel->setText("密码不正确");
            break;
        case LoginResult::NETWORK_ERROR:
            ui->statusLabel->setText("网络错误");
            break;
        case LoginResult::SERVER_ERROR:
            ui->statusLabel->setText("服务器错误");
            break;
        case LoginResult::UNKNOWN_ERROR:
        default:
            ui->statusLabel->setText("发生未知错误");
            break;
    }
}
