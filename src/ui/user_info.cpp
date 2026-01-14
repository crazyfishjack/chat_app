#include "ui/user_info.h"
#include "ui_user_info.h"
#include "services/login_service.h"
#include "services/database_manager.h"
#include "utils/thread_pool_manager.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QImage>
#include <QPixmap>
#include <QCryptographicHash>
#include <QCoreApplication>
#include <QCloseEvent>
#include <QDebug>
#include <QTimer>

// 初始化静态成员变量
UserInfoWindow* UserInfoWindow::m_instance = nullptr;

UserInfoWindow::UserInfoWindow(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::UserInfoWindow),
    m_avatarPath("")
{
    ui->setupUi(this);
    setFixedSize(400, 500);
    initUserInfo();
}

UserInfoWindow* UserInfoWindow::getInstance(QWidget *parent)
{
    if (!m_instance) {
        m_instance = new UserInfoWindow(parent);
    }
    return m_instance;
}

UserInfoWindow::~UserInfoWindow()
{
    delete ui;
    m_instance = nullptr;
}

void UserInfoWindow::showWindow()
{
    initUserInfo();
    show();
    raise();
    activateWindow();
}

void UserInfoWindow::on_changeAvatarButton_clicked()
{
    QString filePath = QFileDialog::getOpenFileName(
        this,
        tr("选择头像"),
        QCoreApplication::applicationDirPath(),
        tr("图片文件 (*.png *.jpg *.jpeg *.bmp)")
    );
    
    if (!filePath.isEmpty()) {
        QImage image(filePath);
        if (image.isNull()) {
            showStatus(tr("选择的文件不是有效的图片"), true);
            return;
        }
        
        // 调整头像大小
        QImage scaledImage = image.scaled(120, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        ui->avatarLabel->setPixmap(QPixmap::fromImage(scaledImage));
        m_avatarPath = filePath;
        showStatus(tr("头像已选择"));
    }
}

void UserInfoWindow::on_saveButton_clicked()
{
    if (!validateInput()) {
        return;
    }
    
    showStatus(tr("正在保存..."));
    qDebug() << "[用户管理界面] 开始保存用户信息";
    
    // 在后台线程中执行保存操作
    QThreadPool::globalInstance()->start([this]() {
        qDebug() << "[用户管理界面] 后台线程开始执行保存操作";
        bool success = updateUserInfo();
        
        if (success) {
            // 更新成功，发送信号
            qDebug() << "[用户管理界面] 用户信息保存成功，发送userInfoUpdated信号";
            emit userInfoUpdated(m_currentUser);
            QMetaObject::invokeMethod(this, [this]() {
                showStatus(tr("保存成功"));
                QTimer::singleShot(1000, this, &UserInfoWindow::close);
                qDebug() << "[用户管理界面] 保存成功，将在1秒后关闭窗口";
            });
        } else {
            QMetaObject::invokeMethod(this, [this]() {
                showStatus(tr("保存失败"), true);
                qDebug() << "[用户管理界面] 保存失败";
            });
        }
    });
}

void UserInfoWindow::closeEvent(QCloseEvent *event)
{
    event->accept();
}

void UserInfoWindow::initUserInfo()
{
    // 获取当前登录用户信息
    auto loginService = LoginServiceFactory::createLoginService();
    m_currentUser = loginService->getCurrentUser();
    
    // 自动填充用户名和昵称到输入框中
    ui->usernameLineEdit->setText(m_currentUser.username);
    ui->nicknameLineEdit->setText(m_currentUser.nickname);
    
    // 设置头像
    if (!m_currentUser.avatar.isEmpty() && QFile::exists(m_currentUser.avatar)) {
        QPixmap avatarPixmap(m_currentUser.avatar);
        ui->avatarLabel->setPixmap(avatarPixmap.scaled(80, 80, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        ui->avatarLabel->setScaledContents(true);
    } else {
        // 默认头像
        QPixmap defaultAvatar(80, 80);
        defaultAvatar.fill(Qt::lightGray);
        ui->avatarLabel->setPixmap(defaultAvatar);
    }
    
    // 清空状态信息和密码输入框
    showStatus("");
    ui->oldPasswordLineEdit->clear();
    ui->newPasswordLineEdit->clear();
    ui->confirmPasswordLineEdit->clear();
    m_avatarPath = "";
    
    qDebug() << "[用户信息窗口] 自动填充用户信息: 用户名=" << m_currentUser.username << ", 昵称=" << m_currentUser.nickname;
}

void UserInfoWindow::showStatus(const QString &message, bool isError)
{
    ui->statusLabel->setText(message);
    if (isError) {
        ui->statusLabel->setStyleSheet("color: #dc3545;");
    } else {
        ui->statusLabel->setStyleSheet("color: #28a745;");
    }
}

bool UserInfoWindow::validateInput()
{
    // 验证用户名
    QString username = ui->usernameLineEdit->text().trimmed();
    if (username.isEmpty()) {
        showStatus(tr("用户名不能为空"), true);
        ui->usernameLineEdit->setFocus();
        return false;
    }
    
    if (username.length() < 3 || username.length() > 20) {
        showStatus(tr("用户名长度必须在3-20个字符之间"), true);
        ui->usernameLineEdit->setFocus();
        return false;
    }
    
    // 验证昵称
    QString nickname = ui->nicknameLineEdit->text().trimmed();
    if (nickname.isEmpty()) {
        showStatus(tr("昵称不能为空"), true);
        ui->nicknameLineEdit->setFocus();
        return false;
    }
    
    if (nickname.length() < 2 || nickname.length() > 30) {
        showStatus(tr("昵称长度必须在2-30个字符之间"), true);
        ui->nicknameLineEdit->setFocus();
        return false;
    }
    
    // 验证密码修改
    QString oldPassword = ui->oldPasswordLineEdit->text();
    QString newPassword = ui->newPasswordLineEdit->text();
    QString confirmPassword = ui->confirmPasswordLineEdit->text();
    
    if (!oldPassword.isEmpty() || !newPassword.isEmpty() || !confirmPassword.isEmpty()) {
        if (oldPassword.isEmpty()) {
            showStatus(tr("请输入旧密码"), true);
            ui->oldPasswordLineEdit->setFocus();
            return false;
        }
        
        if (newPassword.isEmpty()) {
            showStatus(tr("请输入新密码"), true);
            ui->newPasswordLineEdit->setFocus();
            return false;
        }
        
        if (newPassword.length() < 6 || newPassword.length() > 20) {
            showStatus(tr("新密码长度必须在6-20个字符之间"), true);
            ui->newPasswordLineEdit->setFocus();
            return false;
        }
        
        if (confirmPassword != newPassword) {
            showStatus(tr("两次输入的新密码不一致"), true);
            ui->confirmPasswordLineEdit->setFocus();
            return false;
        }
    }
    
    return true;
}

bool UserInfoWindow::updateUserInfo()
{
    qDebug() << "[用户管理界面] 开始执行updateUserInfo方法";
    
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    if (!dbManager.isConnected()) {
        qDebug() << "[用户管理界面] 数据库未连接，更新失败";
        QMetaObject::invokeMethod(this, [this]() {
            showStatus(tr("数据库连接失败，无法保存用户信息"), true);
        });
        return false;
    }
    
    // 创建loginService实例，用于后续操作
    auto loginService = LoginServiceFactory::createLoginService();
    
    // 更新用户名
    QString username = ui->usernameLineEdit->text().trimmed();
    if (username != m_currentUser.username) {
        qDebug() << "[用户管理界面] 更新用户名: 旧用户名=" << m_currentUser.username << ", 新用户名=" << username;
        
        // 检查用户名是否已存在
        if (loginService->isUsernameExists(username)) {
            qDebug() << "[用户管理界面] 用户名已存在: " << username;
            QMetaObject::invokeMethod(this, [this, username]() {
                showStatus(tr("用户名 '%1' 已被使用，请选择其他用户名").arg(username), true);
            });
            return false;
        }
        
        // 更新用户名到数据库
        QString query = QString("UPDATE users SET username = '%1' WHERE id = %2")
                        .arg(username).arg(m_currentUser.userId);
        if (!dbManager.execute(query)) {
            qDebug() << "[用户管理界面] 更新用户名到数据库失败";
            QMetaObject::invokeMethod(this, [this]() {
                showStatus(tr("更新用户名失败，请稍后重试"), true);
            });
            return false;
        }
        m_currentUser.username = username;
        qDebug() << "[用户管理界面] 用户名更新成功";
    }
    
    // 更新昵称
    QString nickname = ui->nicknameLineEdit->text().trimmed();
    if (nickname != m_currentUser.nickname) {
        qDebug() << "[用户管理界面] 更新昵称: 旧昵称=" << m_currentUser.nickname << ", 新昵称=" << nickname;
        QString query = QString("UPDATE users SET nickname = '%1' WHERE id = %2")
                        .arg(nickname).arg(m_currentUser.userId);
        if (!dbManager.execute(query)) {
            qDebug() << "[用户管理界面] 更新昵称到数据库失败";
            QMetaObject::invokeMethod(this, [this]() {
                showStatus(tr("更新昵称失败，请稍后重试"), true);
            });
            return false;
        }
        m_currentUser.nickname = nickname;
        qDebug() << "[用户管理界面] 昵称更新成功";
    }
    
    // 更新头像
    if (!m_avatarPath.isEmpty()) {
        qDebug() << "[用户管理界面] 更新头像: 头像路径=" << m_avatarPath;
        if (!updateAvatar(m_avatarPath)) {
            qDebug() << "[用户管理界面] 更新头像失败";
            QMetaObject::invokeMethod(this, [this]() {
                showStatus(tr("更新头像失败，请稍后重试"), true);
            });
            return false;
        }
        qDebug() << "[用户管理界面] 头像更新成功";
    }
    
    // 修改密码
    QString oldPassword = ui->oldPasswordLineEdit->text();
    QString newPassword = ui->newPasswordLineEdit->text();
    if (!oldPassword.isEmpty() && !newPassword.isEmpty()) {
        qDebug() << "[用户管理界面] 开始修改密码";
        if (!changePassword(oldPassword, newPassword)) {
            qDebug() << "[用户管理界面] 修改密码失败";
            QMetaObject::invokeMethod(this, [this]() {
                showStatus(tr("修改密码失败，旧密码不正确"), true);
            });
            return false;
        }
        qDebug() << "[用户管理界面] 密码修改成功";
        QMetaObject::invokeMethod(this, [this]() {
            showStatus(tr("密码修改成功"));
        });
    }
    
    // 更新loginService中的当前用户信息
    qDebug() << "[用户管理界面] 开始更新loginService中的当前用户信息";
    bool serviceUpdateSuccess = loginService->updateCurrentUser(m_currentUser);
    if (!serviceUpdateSuccess) {
        qDebug() << "[用户管理界面] loginService中的当前用户信息更新失败";
        QMetaObject::invokeMethod(this, [this]() {
            showStatus(tr("更新用户信息到服务层失败"), true);
        });
        return false;
    }
    qDebug() << "[用户管理界面] loginService中的当前用户信息更新成功";
    
    qDebug() << "[用户管理界面] updateUserInfo方法执行完成，更新结果: " << serviceUpdateSuccess;
    return serviceUpdateSuccess;
}

bool UserInfoWindow::updateAvatar(const QString &avatarPath)
{
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    if (!dbManager.isConnected()) {
        return false;
    }
    
    // 这里简化处理，直接存储文件路径
    // 在实际项目中，应该将头像文件保存到服务器或本地特定目录，并存储相对路径
    QString query = QString("UPDATE users SET avatar = '%1' WHERE id = %2")
                    .arg(avatarPath).arg(m_currentUser.userId);
    
    if (dbManager.execute(query)) {
        m_currentUser.avatar = avatarPath;
        return true;
    }
    return false;
}

bool UserInfoWindow::changePassword(const QString &oldPassword, const QString &newPassword)
{
    DatabaseManager& dbManager = DatabaseManager::getInstance();
    if (!dbManager.isConnected()) {
        return false;
    }
    
    // 验证旧密码
    QString encryptedOldPassword = QCryptographicHash::hash(oldPassword.toUtf8(), QCryptographicHash::Sha256).toHex();
    QString checkQuery = QString("SELECT id FROM users WHERE id = %1 AND password = '%2'")
                        .arg(m_currentUser.userId).arg(encryptedOldPassword);
    QSqlQuery result = dbManager.executeQuery(checkQuery);
    if (!result.next()) {
        QMetaObject::invokeMethod(this, [this]() {
            showStatus(tr("旧密码不正确"), true);
        });
        return false;
    }
    
    // 更新密码
    QString encryptedNewPassword = QCryptographicHash::hash(newPassword.toUtf8(), QCryptographicHash::Sha256).toHex();
    QString updateQuery = QString("UPDATE users SET password = '%1' WHERE id = %2")
                        .arg(encryptedNewPassword).arg(m_currentUser.userId);
    
    return dbManager.execute(updateQuery);
}