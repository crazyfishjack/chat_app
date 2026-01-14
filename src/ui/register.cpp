#include "ui/register.h"
// 包含由uic生成的UI头文件
#include "ui_register.h"
// 包含登录服务工厂
#include "services/login_service.h"
// 包含QTimer头文件
#include <QTimer>

/**
 * @brief RegisterWindow构造函数
 * 
 * 初始化UI组件，设置窗口属性，并连接信号和槽
 * @param parent 父窗口指针
 */
RegisterWindow::RegisterWindow(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::RegisterWindow)
{
    // 设置窗口为固定大小，防止用户调整窗口大小
    setFixedSize(400, 400);
    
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
 * @brief RegisterWindow析构函数
 * 
 * 释放UI资源
 */
RegisterWindow::~RegisterWindow()
{
    delete ui;
}

/**
 * @brief 处理注册按钮点击事件
 * 
 * 1. 验证用户输入
 * 2. 调用注册逻辑
 * 3. 处理注册结果
 */
void RegisterWindow::on_registerButton_clicked()
{
    // 清除之前的状态信息
    ui->statusLabel->clear();
    
    // 验证用户输入
    if (!validateInput()) {
        return;
    }
    
    // 获取用户名、密码和昵称
    QString username = ui->usernameLineEdit->text().trimmed();
    QString password = ui->passwordLineEdit->text();
    QString nickname = ui->nicknameLineEdit->text().trimmed();
    
    // 调用注册服务
    RegisterResult result = m_loginService->registerUser(username, password, nickname);
    
    // 处理注册结果
    if (result == RegisterResult::SUCCESS) {
        // 注册成功
        ui->statusLabel->setStyleSheet("color: #28a745; font-size: 12px;");
        ui->statusLabel->setText("注册成功！您可以使用新账号登录了。");
        
        // 发送注册成功信号
        emit registerSuccess();
        
        // 延迟关闭窗口
        QTimer::singleShot(1500, this, &RegisterWindow::close);
    } else {
        // 注册失败，显示错误信息
        showRegisterErrorMessage(result);
    }
}

/**
 * @brief 处理取消按钮点击事件
 * 
 * 关闭注册窗口
 */
void RegisterWindow::on_cancelButton_clicked()
{
    // 关闭注册窗口
    close();
}

/**
 * @brief 验证用户输入
 * 
 * 检查用户名、密码和昵称是否符合要求，以及两次密码是否一致
 * @return bool 验证通过返回true，否则返回false
 */
bool RegisterWindow::validateInput()
{
    // 检查用户名是否为空
    if (ui->usernameLineEdit->text().trimmed().isEmpty()) {
        ui->statusLabel->setText("用户名不能为空");
        ui->usernameLineEdit->setFocus();
        return false;
    }
    
    // 检查用户名长度
    QString username = ui->usernameLineEdit->text().trimmed();
    if (username.length() < 3 || username.length() > 20) {
        ui->statusLabel->setText("用户名长度必须在3-20个字符之间");
        ui->usernameLineEdit->setFocus();
        return false;
    }
    
    // 检查昵称是否为空
    if (ui->nicknameLineEdit->text().trimmed().isEmpty()) {
        ui->statusLabel->setText("昵称不能为空");
        ui->nicknameLineEdit->setFocus();
        return false;
    }
    
    // 检查昵称长度
    QString nickname = ui->nicknameLineEdit->text().trimmed();
    if (nickname.length() < 2 || nickname.length() > 30) {
        ui->statusLabel->setText("昵称长度必须在2-30个字符之间");
        ui->nicknameLineEdit->setFocus();
        return false;
    }
    
    // 检查密码是否为空
    if (ui->passwordLineEdit->text().isEmpty()) {
        ui->statusLabel->setText("密码不能为空");
        ui->passwordLineEdit->setFocus();
        return false;
    }
    
    // 检查密码长度
    QString password = ui->passwordLineEdit->text();
    if (password.length() < 6 || password.length() > 20) {
        ui->statusLabel->setText("密码长度必须在6-20个字符之间");
        ui->passwordLineEdit->setFocus();
        return false;
    }
    
    // 检查确认密码是否与密码一致
    if (ui->confirmPasswordLineEdit->text() != password) {
        ui->statusLabel->setText("两次输入的密码不一致");
        ui->confirmPasswordLineEdit->setFocus();
        return false;
    }
    
    return true;
}

/**
 * @brief 根据注册结果显示错误信息
 * 
 * @param result 注册结果
 */
void RegisterWindow::showRegisterErrorMessage(RegisterResult result)
{
    switch (result) {
        case RegisterResult::USERNAME_EXISTS:
            ui->statusLabel->setText("用户名已存在");
            break;
        case RegisterResult::INVALID_USERNAME:
            ui->statusLabel->setText("用户名格式无效");
            break;
        case RegisterResult::INVALID_PASSWORD:
            ui->statusLabel->setText("密码格式无效");
            break;
        case RegisterResult::INVALID_NICKNAME:
            ui->statusLabel->setText("昵称格式无效");
            break;
        case RegisterResult::SERVER_ERROR:
            ui->statusLabel->setText("服务器错误，请稍后重试");
            break;
        case RegisterResult::NETWORK_ERROR:
            ui->statusLabel->setText("网络错误，请检查网络连接");
            break;
        case RegisterResult::UNKNOWN_ERROR:
        default:
            ui->statusLabel->setText("发生未知错误，请稍后重试");
            break;
    }
}
