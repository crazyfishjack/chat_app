#include "ui/main_window.h"
#include "ui_main_window.h"
#include "services/login_service.h"
#include "ui/add_friend_dialog.h"
#include "ui/user_info.h"
#include "ui/chat_window.h"
#include "services/redis_manager.h"
#include <QListWidgetItem>
#include <QInputDialog>
#include <QMessageBox>
#include <QMenu>
#include <QJsonDocument>
#include <QFile>
#include <memory>
#include <QDebug>

MainWindow::MainWindow(std::unique_ptr<ILoginService> loginService, const QString &username, QWidget *parent) :
    QMainWindow(parent),
    m_currentUserId(0),
    ui(new Ui::MainWindow),
    m_currentUsername(username),
    m_loginService(std::move(loginService)),
    m_redisManager(&RedisManager::getInstance()),
    m_addFriendDialog(nullptr)
{
    qDebug() << "[主窗口] 开始构造函数，线程ID:" << QThread::currentThreadId();
    
    qDebug() << "[主窗口] 调用ui->setupUi(this)";
    ui->setupUi(this);
    qDebug() << "[主窗口] ui->setupUi(this)完成";
    
    qDebug() << "[主窗口] 调用initUI()";
    initUI();
    qDebug() << "[主窗口] initUI()完成";
    
    qDebug() << "[主窗口] 初始化RedisManager单例";
    qDebug() << "[主窗口] RedisManager实例地址:" << m_redisManager;
    
    // 在主线程中初始化Redis，确保线程安全
    qDebug() << "[主窗口] 调用initRedis()";
    initRedis();
    qDebug() << "[主窗口] initRedis()完成";
    
    // 连接Redis消息信号，使用QueuedConnection确保UI更新在主线程执行
    qDebug() << "[主窗口] 连接Redis消息信号";
    connect(m_redisManager, &RedisManager::messageReceived, this, &MainWindow::handleRedisMessage, Qt::QueuedConnection);
    
    // 连接聊天消息信号
    connect(m_redisManager, &RedisManager::chatMessageReceived, this, &MainWindow::updateMessageList, Qt::QueuedConnection);
    qDebug() << "[主窗口] Redis消息信号和聊天消息信号连接完成";
    
    // 初始化Redis，将在主线程中处理Redis连接和消息
    
    // 初始化信号连接
    connect(ui->messageList, &QListWidget::itemClicked, this, [this](QListWidgetItem *item) {
        // 恢复正常样式：黑色普通字体
        QFont font = item->font();
        font.setBold(false);
        item->setFont(font);
        item->setTextColor(Qt::black);
        
        // 获取用户名数据
        QString username = item->data(Qt::UserRole).toString();
        
        // 检查是否为空状态项（没有设置用户名数据）
        if (username.isEmpty()) {
            // 空状态项，不处理点击事件
            return;
        }
        
        // 检查联系人关系是否仍然存在
        QList<UserInfo> contacts = m_loginService->getContactList();
        bool isContact = false;
        for (const UserInfo &contact : contacts) {
            if (contact.username == username) {
                isContact = true;
                // 打开聊天窗口
                openChatWindow(contact);
                break;
            }
        }
        
        if (!isContact) {
            // 联系人关系不存在，显示提示
            QMessageBox::information(this, tr("联系人状态"), tr("对方已将你删除"));
        }
    });
    
    // 为消息列表添加右键菜单
    ui->messageList->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->messageList, &QListWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
        QListWidgetItem *item = ui->messageList->itemAt(pos);
        if (item) {
            // 检查是否是空状态项
            QString itemText = item->text();
            if (itemText == "怎么没人给我发消息！") {
                return; // 空状态项不显示右键菜单
            }
            
            QMenu contextMenu("消息操作", this);
            QAction *deleteAction = contextMenu.addAction("删除消息");
            
            QAction *selectedAction = contextMenu.exec(ui->messageList->mapToGlobal(pos));
            if (selectedAction == deleteAction) {
                // 显示确认对话框
                QMessageBox::StandardButton reply = QMessageBox::question(
                    this, 
                    tr("删除消息"), 
                    tr("确定要删除这条消息吗？"),
                    QMessageBox::Yes | QMessageBox::No, 
                    QMessageBox::No
                );
                
                if (reply == QMessageBox::Yes) {
                    // 从消息列表中移除该项
                    int row = ui->messageList->row(item);
                    delete ui->messageList->takeItem(row);
                }
            }
        }
    });
    
    // 连接联系人列表项点击事件
    connect(ui->contactList, &QListWidget::itemClicked, this, &MainWindow::onContactListItemClicked);
    
    // 使用线程池执行初始数据加载
    QThreadPool::globalInstance()->start([this]() {
        // 加载初始数据（在后台线程）
        QList<UserInfo> messages = m_loginService->getContactList();
        QList<UserInfo> contacts = m_loginService->getContactList();
        int friendRequestCount = m_loginService->getPendingFriendRequestCount();
        
        // 发送信号到主线程更新UI
        QMetaObject::invokeMethod(this, [this, messages, contacts, friendRequestCount]() {
            // 加载消息列表
            ui->messageList->clear();
            if (messages.isEmpty()) {
                QListWidgetItem *item = new QListWidgetItem("怎么没人给我发消息！", ui->messageList);
                item->setSizeHint(QSize(0, 50));
                item->setFlags(item->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEnabled);
                ui->messageList->addItem(item);
            } else {
                for (const UserInfo &contact : messages) {
                    QListWidgetItem *item = new QListWidgetItem(
                        QString("[消息] %1").arg(contact.nickname), 
                        ui->messageList
                    );
                    item->setData(Qt::UserRole, contact.username);
                    item->setSizeHint(QSize(0, 50));
                    ui->messageList->addItem(item);
                }
            }
            
            // 加载联系人列表
            ui->contactList->clear();
            if (contacts.isEmpty()) {
                QListWidgetItem *item = new QListWidgetItem("快去找新的朋友吧~", ui->contactList);
                item->setSizeHint(QSize(0, 50));
                item->setFlags(item->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEnabled);
                ui->contactList->addItem(item);
            } else {
                for (const UserInfo &contact : contacts) {
                    QListWidgetItem *item = new QListWidgetItem(contact.nickname, ui->contactList);
                    item->setData(Qt::UserRole, contact.username);
                    item->setSizeHint(QSize(0, 50));
                    ui->contactList->addItem(item);
                }
            }
            
            // 更新好友请求数量
            if (friendRequestCount > 0) {
                ui->addFriendButton->setProperty("class", "newRequest");
            } else {
                ui->addFriendButton->setProperty("class", "");
            }
            ui->addFriendButton->style()->polish(ui->addFriendButton);
        });
    });
    qDebug() << "MainWindow: Initial data loading started in thread pool";
    
    connect(ui->contactList, &QListWidget::itemClicked, this, [this](QListWidgetItem *item) {
        // 获取用户名数据
        QString username = item->data(Qt::UserRole).toString();
        
        // 检查是否为空状态项（没有设置用户名数据）
        if (username.isEmpty()) {
            // 空状态项，不处理点击事件
            return;
        }
        
        // 处理新消息按钮点击
        if (username == "__new_message__") {
            // 弹出选择联系人或输入用户名的对话框
            bool ok;
            QString receiverUsername = QInputDialog::getText(this, tr("发送新消息"),
                                                             tr("请输入联系人用户名:"), QLineEdit::Normal,
                                                             "", &ok);
            
            if (ok && !receiverUsername.isEmpty()) {
                // 检查联系人是否存在
                if (m_loginService->isUsernameExists(receiverUsername)) {
                    // 检查是否已是联系人
                    QList<UserInfo> contacts = m_loginService->getContactList();
                    bool isContact = false;
                    for (const UserInfo &contact : contacts) {
                        if (contact.username == receiverUsername) {
                            isContact = true;
                            break;
                        }
                    }
                    
                    if (isContact) {
                        // 直接进入聊天界面
                        QMessageBox::information(this, tr("发送新消息"), tr("进入与 %1 的聊天界面").arg(receiverUsername));
                        // 这里可以添加进入聊天界面的逻辑
                    } else {
                        // 提示用户需要先添加为联系人
                        QMessageBox::information(this, tr("发送新消息"), tr("需要先添加 %1 为联系人").arg(receiverUsername));
                        // 这里可以添加跳转到添加联系人的逻辑
                    }
                } else {
                    QMessageBox::warning(this, tr("发送新消息"), tr("未找到用户 %1").arg(receiverUsername));
                }
            }
        } else {
            // 处理普通联系人点击
            // 检查联系人关系是否仍然存在
            QList<UserInfo> contacts = m_loginService->getContactList();
            bool isContact = false;
            for (const UserInfo &contact : contacts) {
                if (contact.username == username) {
                    isContact = true;
                    break;
                }
            }
            
            if (isContact) {
                // 联系人关系存在，进入聊天界面
                for (const UserInfo &contact : contacts) {
                    if (contact.username == username) {
                        // 打开聊天窗口，不弹出确认窗口
                        openChatWindow(contact);
                        break;
                    }
                }
            } else {
                // 联系人关系不存在，显示"对方已将你删除"
                QMessageBox::information(this, tr("联系人状态"), tr("对方已将你删除"));
            }
        }
    });
    
    // 为联系人列表添加右键菜单
    ui->contactList->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->contactList, &QListWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
        QListWidgetItem *item = ui->contactList->itemAt(pos);
        if (item) {
            // 检查是否是空状态项
            QString itemText = item->text();
            if (itemText == "快去找新的朋友吧~") {
                return; // 空状态项不显示右键菜单
            }
            
            QMenu contextMenu("联系人操作", this);
            QAction *deleteAction = contextMenu.addAction("删除联系人");
            
            QAction *selectedAction = contextMenu.exec(ui->contactList->mapToGlobal(pos));
            if (selectedAction == deleteAction) {
                QString username = item->data(Qt::UserRole).toString();
                QString nickname = item->text();
                
                // 显示确认对话框
                QMessageBox::StandardButton reply = QMessageBox::question(
                    this, 
                    tr("删除联系人"), 
                    tr("确定要删除联系人 %1 吗？").arg(nickname),
                    QMessageBox::Yes | QMessageBox::No, 
                    QMessageBox::No
                );
                
                if (reply == QMessageBox::Yes) {
                    // 调用登录服务删除联系人
                    if (m_loginService->removeContact(username)) {
                        QMessageBox::information(this, tr("删除联系人"), tr("联系人 %1 已删除！").arg(nickname));
                        // 重新加载联系人列表
                        loadContactList();
                    } else {
                        QMessageBox::warning(this, tr("删除联系人"), tr("删除联系人失败，请稍后重试！"));
                    }
                }
            }
        }
    });
    
    // 为用户头像按钮添加右键菜单
    ui->avatarButton->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->avatarButton, &QPushButton::customContextMenuRequested, this, [this](const QPoint &pos) {
        QMenu contextMenu("用户菜单", this);
        contextMenu.addAction("修改资料");
        contextMenu.addAction("修改密码");
        contextMenu.addAction("隐私设置");
        contextMenu.addSeparator();
        contextMenu.addAction("退出登录");
        
        QAction *selectedAction = contextMenu.exec(ui->avatarButton->mapToGlobal(pos));
        if (selectedAction) {
            QString actionText = selectedAction->text();
            if (actionText == "退出登录") {
                // 这里可以添加退出登录逻辑
                QMessageBox::information(this, tr("退出登录"), tr("退出登录功能待实现"));
            }
        }
    });
    

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initUI()
{
    // 设置窗口大小和标题
    resize(800, 600);
    
    // 获取当前用户信息
    UserInfo currentUser = m_loginService->getCurrentUser();
    
    if (!currentUser.username.isEmpty()) {
        // 设置窗口标题，使用昵称或用户名
        QString displayName = currentUser.nickname.isEmpty() ? currentUser.username : currentUser.nickname;
        setWindowTitle(QString("聊天应用 - %1").arg(displayName));
        
        // 设置昵称标签，字体较大
        if (!currentUser.nickname.isEmpty()) {
            ui->nicknameLabel->setText(currentUser.nickname);
        } else {
            ui->nicknameLabel->setText(currentUser.username);
        }
        
        // 设置用户名标签，字体较小
        ui->usernameLabel->setText(currentUser.username);
    } else {
        setWindowTitle("聊天应用");
        ui->nicknameLabel->setText("用户");
        ui->usernameLabel->setText("用户名");
    }
}

void MainWindow::loadMessageList()
{
    qDebug() << "[调试] MainWindow::loadMessageList 开始执行";
    
    ui->messageList->clear();
    qDebug() << "[调试] 消息列表已清空";
    
    // 从登录服务获取联系人列表
    qDebug() << "[调试] 调用m_loginService->getContactList()";
    QList<UserInfo> contacts = m_loginService->getContactList();
    qDebug() << "[调试] 获取到" << contacts.size() << "个联系人作为消息列表";
    
    if (contacts.isEmpty()) {
        // 没有联系人时显示空状态背景文字
        qDebug() << "[调试] 消息列表为空，设置背景提示文字";
        // 清空列表
        ui->messageList->clear();
        // 设置背景文字
        ui->messageList->setStyleSheet(
            "QListWidget::item:selected { background-color: transparent; } "
            "QListWidget { background-color: #f5f5f5; } "
            "QListWidget::item { height: 50px; } "
        );
        // 添加空状态背景文字
        QLabel *emptyLabel = new QLabel("怎么没人给我发消息！", ui->messageList);
        emptyLabel->setAlignment(Qt::AlignCenter);
        emptyLabel->setStyleSheet("color: #999; font-size: 14px;");
        ui->messageList->setItemWidget(new QListWidgetItem(ui->messageList), emptyLabel);
        qDebug() << "[调试] 空状态背景文字添加完成";
    } else {
        // 有联系人时恢复默认样式
        ui->messageList->setStyleSheet("");
        // 清空列表
        ui->messageList->clear();
        // 有联系人时显示消息列表
        qDebug() << "[调试] 添加" << contacts.size() << "个消息项";
        for (const UserInfo &contact : contacts) {
            QListWidgetItem *item = new QListWidgetItem(
                QString("[消息] %1").arg(contact.nickname), 
                ui->messageList
            );
            item->setData(Qt::UserRole, contact.username);
            item->setSizeHint(QSize(0, 50));
            ui->messageList->addItem(item);
        }
        qDebug() << "[调试] 消息项添加完成";
    }
    
    qDebug() << "[调试] MainWindow::loadMessageList 执行完成";
    
    // 强制刷新UI，确保每次都能正确显示最新消息列表
    ui->messageList->update();
    ui->messageList->repaint();
    qDebug() << "[调试] 已强制刷新消息列表UI";
}

void MainWindow::loadContactList()
{
    qDebug() << "[调试] MainWindow::loadContactList 开始执行";
    
    ui->contactList->clear();
    qDebug() << "[调试] 联系人列表已清空";
    
    // 从登录服务获取联系人列表
    qDebug() << "[调试] 调用m_loginService->getContactList()";
    QList<UserInfo> contacts = m_loginService->getContactList();
    qDebug() << "[调试] 获取到" << contacts.size() << "个联系人";
    
    if (contacts.isEmpty()) {
        // 没有联系人时，显示空状态背景文字
        qDebug() << "[调试] 联系人列表为空，设置背景提示文字";
        // 清空列表
        ui->contactList->clear();
        // 设置背景文字
        ui->contactList->setStyleSheet(
            "QListWidget::item:selected { background-color: transparent; } "
            "QListWidget { background-color: #f5f5f5; } "
            "QListWidget::item { height: 50px; } "
        );
        // 添加空状态背景文字
        QLabel *emptyLabel = new QLabel("快去找新的朋友吧~", ui->contactList);
        emptyLabel->setAlignment(Qt::AlignCenter);
        emptyLabel->setStyleSheet("color: #999; font-size: 14px;");
        ui->contactList->setItemWidget(new QListWidgetItem(ui->contactList), emptyLabel);
        qDebug() << "[调试] 空状态背景文字添加完成";
    } else {
        // 有联系人时恢复默认样式
        ui->contactList->setStyleSheet("");
        // 清空列表
        ui->contactList->clear();
        // 有联系人时显示联系人列表
        qDebug() << "[调试] 添加" << contacts.size() << "个联系人项";
        for (const UserInfo &contact : contacts) {
            QListWidgetItem *item = new QListWidgetItem(contact.nickname, ui->contactList);
            item->setData(Qt::UserRole, contact.username);
            item->setSizeHint(QSize(0, 50));
            ui->contactList->addItem(item);
            
            // 生成聊天频道名称，与ChatWindow保持一致的逻辑
            QString currentUsername = m_loginService->getCurrentUser().username;
            QString channel;
            if (currentUsername < contact.username) {
                channel = QString("chat:%1:%2").arg(currentUsername).arg(contact.username);
            } else {
                channel = QString("chat:%1:%2").arg(contact.username).arg(currentUsername);
            }
            
            // 订阅聊天频道
            qDebug() << "[主窗口] 订阅聊天频道: " << channel;
            m_redisManager->subscribeChannel(channel);
        }
        qDebug() << "[调试] 联系人项添加完成";
    }
    
    qDebug() << "[调试] MainWindow::loadContactList 执行完成";
    
    // 强制刷新UI，确保每次都能正确显示最新联系人列表
    ui->contactList->update();
    ui->contactList->repaint();
    qDebug() << "[调试] 已强制刷新联系人列表UI";
}

void MainWindow::showUserManagement()
{
    UserInfoWindow* userInfoWindow = UserInfoWindow::getInstance(this);
    // 确保只连接一次信号
    static bool connected = false;
    if (!connected) {
        connect(userInfoWindow, &UserInfoWindow::userInfoUpdated, this, &MainWindow::onUserInfoUpdated);
        connected = true;
    }
    userInfoWindow->showWindow();
}

void MainWindow::on_avatarButton_clicked()
{
    // 点击用户头像，进入用户管理界面
    showUserManagement();
}

void MainWindow::on_avatarButton_doubleClicked()
{
    // 双击用户头像，刷新用户信息
    QMessageBox::information(this, tr("刷新用户信息"), tr("用户信息刷新功能待实现"));
}

void MainWindow::on_addFriendButton_clicked()
{
    qDebug() << "[调试] on_addFriendButton_clicked 开始执行";
    
    // 如果对话框已经存在，直接显示
    if (m_addFriendDialog) {
        qDebug() << "[调试] 添加好友对话框已存在，直接显示";
        m_addFriendDialog->show();
        m_addFriendDialog->raise();
        m_addFriendDialog->activateWindow();
        qDebug() << "[调试] 添加好友对话框已显示";
        return;
    }
    
    // 创建共享指针包装的loginService
    qDebug() << "[调试] 创建共享指针包装的loginService";
    std::shared_ptr<ILoginService> sharedLoginService = std::shared_ptr<ILoginService>(m_loginService.get(), [](ILoginService*) {});
    qDebug() << "[调试] 共享指针创建完成";
    
    // 创建并显示添加好友对话框
    qDebug() << "[调试] 创建添加好友对话框";
    m_addFriendDialog = new AddFriendDialog(sharedLoginService, this);
    qDebug() << "[调试] 添加好友对话框创建完成，地址: " << reinterpret_cast<quintptr>(m_addFriendDialog);
    
    // 直接在主线程中使用对话框，不再使用独立线程
    qDebug() << "[调试] 添加好友对话框在主线程中使用，线程ID: " << QThread::currentThreadId();
    
    m_addFriendDialog->setAttribute(Qt::WA_DeleteOnClose); // 关闭时自动删除
    qDebug() << "[调试] 设置对话框关闭时自动删除";
    
    m_addFriendDialog->show();
    qDebug() << "[调试] 添加好友对话框已显示";
    
    // 连接对话框的信号，使用QueuedConnection确保主线程处理UI更新
    qDebug() << "[调试] 连接对话框的requestSent信号";
    connect(m_addFriendDialog, &AddFriendDialog::requestSent, this, [this](bool success, const QString &message) {
        qDebug() << "[调试] 收到requestSent信号，成功: " << success << "，消息: " << message;
        // 发送请求后，对方可能立即回复，所以需要检查自己的请求列表
        // 虽然可能性较小，但为了保险起见，这里也调用updateFriendRequestCount
        updateFriendRequestCount();
        
        Q_UNUSED(success);
        Q_UNUSED(message);
    }, Qt::QueuedConnection);
    
    // 连接处理请求完成信号，使用QueuedConnection确保主线程处理UI更新
    qDebug() << "[调试] 连接对话框的requestHandled信号";
    connect(m_addFriendDialog, &AddFriendDialog::requestHandled, this, [this](bool success, const QString &message) {
        qDebug() << "[调试] 收到requestHandled信号，成功: " << success << "，消息: " << message;
        
        if (success) {
            // 更新好友请求数量
            qDebug() << "[调试] 调用updateFriendRequestCount()";
            updateFriendRequestCount();
            qDebug() << "[调试] updateFriendRequestCount()执行完成";
            
            // 重新加载联系人列表
            qDebug() << "[调试] 调用loadContactList()";
            loadContactList();
            qDebug() << "[调试] loadContactList()执行完成";
            
            // 重新加载消息列表
            qDebug() << "[调试] 调用loadMessageList()";
            loadMessageList();
            qDebug() << "[调试] loadMessageList()执行完成";
        }
        
        Q_UNUSED(success);
        Q_UNUSED(message);
    }, Qt::QueuedConnection);
    
    // 连接对话框关闭信号，清理指针
    qDebug() << "[调试] 连接对话框的destroyed信号";
    connect(m_addFriendDialog, &QDialog::destroyed, this, [this]() {
        qDebug() << "[调试] 收到对话框destroyed信号，清理指针";
        m_addFriendDialog = nullptr;
        qDebug() << "[调试] 对话框指针已清理";
    });
    
    qDebug() << "[调试] on_addFriendButton_clicked 执行完成";
}

void MainWindow::updateFriendRequestCount()
{
    // 确保在主线程中执行
    if (QThread::currentThread() != this->thread()) {

        QMetaObject::invokeMethod(this, &MainWindow::updateFriendRequestCount, Qt::QueuedConnection);
        return;
    }
    
    // 获取待处理好友请求数量
    int count = m_loginService->getPendingFriendRequestCount();
    

    
    // 先移除旧属性，确保样式会被重新应用
    ui->addFriendButton->setProperty("class", "");
    
    // 立即重新设置属性
    if (count > 0) {
        ui->addFriendButton->setProperty("class", "newRequest");
    }
    
    // 强制Qt重新应用样式
    QStyle *style = ui->addFriendButton->style();
    if (style) {
        style->polish(ui->addFriendButton);

    }
    
    // 确保按钮立即重绘
    ui->addFriendButton->update();
    ui->addFriendButton->repaint();
    

}

void MainWindow::initRedis()
{
    qDebug() << "[主窗口] 开始initRedis()，线程ID:" << QThread::currentThreadId();
    qDebug() << "[主窗口] RedisManager实例地址:" << m_redisManager;
    qDebug() << "[主窗口] m_loginService实例地址:" << m_loginService.get();
    
    // 获取当前用户ID，确保在主线程获取
    qDebug() << "[主窗口] 调用m_loginService->getCurrentUser()";
    UserInfo currentUser = m_loginService->getCurrentUser();
    qDebug() << "[主窗口] m_loginService->getCurrentUser()返回: ID=" << currentUser.userId << ", 用户名=" << currentUser.username << ", 昵称=" << currentUser.nickname;
    
    // 保存当前用户ID，用于后续操作
    m_currentUserId = currentUser.userId;
    qDebug() << "[主窗口] m_currentUserId设置为:" << m_currentUserId;
    
    // 直接连接到Redis服务器，不使用异步连接
    qDebug() << "[主窗口] 开始连接Redis服务器，参数: 127.0.0.1, 6379, 111";
    bool connectSuccess = m_redisManager->connectToRedis("127.0.0.1", 6379, "111");
    qDebug() << "[主窗口] RedisManager::connectToRedis返回:" << connectSuccess;
    
    if (connectSuccess) {
        qDebug() << "[主窗口] Redis连接成功";
        
        // 订阅当前用户的专属频道
        QString channel = QString("chat:user:%1").arg(currentUser.userId);
        qDebug() << "[主窗口] 准备订阅频道: " << channel;
        bool subscribeSuccess = m_redisManager->subscribeChannel(channel);
        qDebug() << "[主窗口] 订阅频道" << channel << "结果:" << subscribeSuccess;
        if (subscribeSuccess) {
            qDebug() << "[调试] 成功订阅频道: " << channel;
            
            // 初始化时检查一次待处理的好友请求数量
            updateFriendRequestCount();
            
            // 立即刷新联系人列表，确保列表是最新的
            loadContactList();
            loadMessageList();
        } else {
            qDebug() << "[调试] 订阅频道失败: " << m_redisManager->getLastError();
        }
    } else {
        qDebug() << "[调试] Redis连接失败: " << m_redisManager->getLastError();
    }
    
    qDebug() << "[调试] Redis初始化完成";
}

void MainWindow::handleRedisMessage(const QString &channel, const QJsonObject &message)
{
    // 输出收到消息的详细日志
    qDebug() << "[Redis消息] 收到频道消息！当前线程: " << QThread::currentThreadId();
    qDebug() << "[Redis消息] 频道: " << channel;
    qDebug() << "[Redis消息] 完整消息内容: " << QJsonDocument(message).toJson(QJsonDocument::Compact);
    
    // 检查消息类型
    QString messageType = message["type"].toString();
    qDebug() << "[Redis消息] 消息类型: " << messageType;
    
    if (messageType == "friend_request") {
        // 输出明确的好友请求日志提示
        qDebug() << "[好友请求] 收到好友请求！";
        qDebug() << "[好友请求] 发送者ID: " << message["sender_id"].toInt();
        qDebug() << "[好友请求] 发送者用户名: " << message["sender_username"].toString();
        qDebug() << "[好友请求] 发送者昵称: " << message["sender_nickname"].toString();
        
        // 调用统一的按钮状态更新函数
        qDebug() << "[好友请求] 调用统一的按钮状态更新函数";
        updateFriendRequestCount();
        
        // 刷新好友请求列表
        qDebug() << "[好友请求] 开始刷新好友请求列表";
        refreshFriendRequests();
        qDebug() << "[好友请求] 完成刷新好友请求列表";
    } else if (messageType == "friend_request_response") {
        // 输出明确的好友请求响应日志提示
        qDebug() << "[好友请求] 好友请求处理结果已更新！";
        qDebug() << "[好友请求] 请求ID: " << message["request_id"].toInt();
        qDebug() << "[好友请求] 处理状态: " << message["status"].toString();
        qDebug() << "[好友请求] 接收者ID: " << message["receiver_id"].toInt();
        qDebug() << "[好友请求] 接收者用户名: " << message["receiver_username"].toString();
        qDebug() << "[好友请求] 接收者昵称: " << message["receiver_nickname"].toString();
        
        // 调用统一的按钮状态更新函数
        qDebug() << "[好友请求] 调用统一的按钮状态更新函数";
        updateFriendRequestCount();
        
        // 刷新好友请求列表
        qDebug() << "[好友请求] 开始刷新好友请求列表";
        refreshFriendRequests();
        qDebug() << "[好友请求] 完成刷新好友请求列表";
        
        // 只有当好友请求被接受时，才刷新联系人列表和消息列表
        // 因为只有在这种情况下才会有新的联系人添加
        QString status = message["status"].toString();
        if (status == "accepted") {
            qDebug() << "[好友请求] 好友请求被接受，开始刷新联系人列表和消息列表";
            
            // 立即刷新联系人列表，确保显示新添加的好友
            loadContactList();
            
            // 立即刷新消息列表，确保显示最新的消息状态
            loadMessageList();
            
            qDebug() << "[好友请求] 完成刷新联系人列表和消息列表";
            
            // 向Redis发送一条确认消息，代表已接收到好友请求同意消息
            QJsonObject ackMessage;
            ackMessage["type"] = "friend_request_response_ack";
            ackMessage["request_id"] = message["request_id"].toInt();
            ackMessage["sender_id"] = m_currentUserId;
            ackMessage["sender_username"] = m_currentUsername;
            
            // 获取好友请求的发起者ID，即当前用户的好友请求的发送者
            // 从friend_request_response消息中，我们需要将确认消息发送给消息的发送者
            // 即，当111收到好友请求同意消息时，需要将确认消息发送给aaa
            int initiatorId = message["receiver_id"].toInt(); // 好友请求的接收者ID，即当前用户的ID
            QString initiatorUsername = message["receiver_username"].toString();
            
            ackMessage["receiver_id"] = initiatorId;
            ackMessage["receiver_username"] = initiatorUsername;
            ackMessage["status"] = status;
            ackMessage["acknowledged_at"] = QDateTime::currentDateTime().toString(Qt::ISODate);
            ackMessage["original_message"] = message;
            
            // 发布到一个特殊的确认频道，方便所有客户端查看
            QString ackChannel = "chat:friend_request_confirmations";
            qDebug() << "[Redis] 发送好友请求响应确认消息到公共频道: " << ackChannel;
            qDebug() << "[Redis] 确认消息内容: " << QJsonDocument(ackMessage).toJson(QJsonDocument::Compact);
            
            bool publishSuccess = m_redisManager->publishMessage(ackChannel, ackMessage);
            if (publishSuccess) {
                qDebug() << "[Redis] 已成功发送好友请求响应确认消息到公共频道";
            } else {
                qDebug() << "[Redis错误] 发送好友请求响应确认消息到公共频道失败: " << m_redisManager->getLastError();
            }
            
            // 同时发送给好友请求的发起者频道，即aaa的频道
            // 当111收到好友请求同意消息时，message["receiver_id"]是aaa的ID，所以我们将确认消息发送到aaa的频道
            QString targetChannel = QString("chat:user:%1").arg(initiatorId);
            qDebug() << "[Redis] 发送好友请求响应确认消息到发起者频道: " << targetChannel;
            publishSuccess = m_redisManager->publishMessage(targetChannel, ackMessage);
            if (publishSuccess) {
                qDebug() << "[Redis] 已成功发送好友请求响应确认消息到发起者频道";
            } else {
                qDebug() << "[Redis错误] 发送好友请求响应确认消息到发起者频道失败: " << m_redisManager->getLastError();
            }
            
            // 同时发送给自己的频道，确保自己能看到确认消息
            QString selfChannel = QString("chat:user:%1").arg(m_currentUserId);
            qDebug() << "[Redis] 发送好友请求响应确认消息到自己频道: " << selfChannel;
            publishSuccess = m_redisManager->publishMessage(selfChannel, ackMessage);
            if (publishSuccess) {
                qDebug() << "[Redis] 已成功发送好友请求响应确认消息到自己频道";
            } else {
                qDebug() << "[Redis错误] 发送好友请求响应确认消息到自己频道失败: " << m_redisManager->getLastError();
            }
        } else {
            qDebug() << "[好友请求] 好友请求被拒绝，无需刷新联系人列表";
        }
    } else if (messageType == "chat") {
        // 处理聊天消息
        qDebug() << "[聊天消息] 收到聊天消息！";
        qDebug() << "[聊天消息] 发送者: " << message["sender"].toString();
        qDebug() << "[聊天消息] 接收者: " << message["receiver"].toString();
        qDebug() << "[聊天消息] 内容: " << message["content"].toString();
        
        // 检查是否是发给当前用户的消息
        if (message["receiver"].toString() == m_currentUsername) {
            // 构造Message对象
            Message chatMessage;
            chatMessage.senderId = 0; // 暂时设为0，后续可以从数据库获取
            chatMessage.receiverId = 0; // 暂时设为0，后续可以从数据库获取
            chatMessage.senderUsername = message["sender"].toString();
            chatMessage.receiverUsername = message["receiver"].toString();
            chatMessage.content = message["content"].toString();
            chatMessage.timestamp = QDateTime::fromString(message["timestamp"].toString(), Qt::ISODate);
            chatMessage.type = static_cast<MessageType>(message["msg_type"].toInt());
            
            // 更新主界面消息列表
            updateMessageList(chatMessage);
        }
    } else {
        // 其他类型的消息，输出完整的消息内容
        qDebug() << "[Redis消息] 其他类型消息内容: " << QJsonDocument(message).toJson(QJsonDocument::Compact);
    }
}

void MainWindow::refreshFriendRequests()
{
    // 如果对话框存在，调用其公共刷新方法
    if (m_addFriendDialog) {
        // 确保在主线程中执行刷新
        QMetaObject::invokeMethod(m_addFriendDialog, "refreshRequests", Qt::QueuedConnection);
    }
}

void MainWindow::onUserInfoUpdated(const UserInfo& userInfo)
{
    qDebug() << "[主窗口] 收到用户信息更新信号，开始更新界面";
    
    qDebug() << "[主窗口] 获取到最新用户信息: 用户ID=" << userInfo.userId << ", 用户名=" << userInfo.username << ", 昵称=" << userInfo.nickname;
    
    // 更新当前用户信息的成员变量
    m_currentUserId = userInfo.userId;
    m_currentUsername = userInfo.username;
    qDebug() << "[主窗口] 更新成员变量成功";
    
    // 更新窗口标题，使用最新的昵称或用户名
    QString displayName = userInfo.nickname.isEmpty() ? userInfo.username : userInfo.nickname;
    setWindowTitle(QString("聊天应用 - %1").arg(displayName));
    qDebug() << "[主窗口] 更新窗口标题成功: " << displayName;
    
    // 明确更新昵称显示组件
    QString nicknameText = userInfo.nickname.isEmpty() ? userInfo.username : userInfo.nickname;
    qDebug() << "[主窗口] 更新昵称显示组件: " << nicknameText;
    ui->nicknameLabel->setText(nicknameText);
    
    // 明确更新用户名显示组件
    qDebug() << "[主窗口] 更新用户名显示组件: " << userInfo.username;
    ui->usernameLabel->setText(userInfo.username);
    
    // 更新头像
    if (!userInfo.avatar.isEmpty() && QFile::exists(userInfo.avatar)) {
        qDebug() << "[主窗口] 更新头像: " << userInfo.avatar;
        QPixmap avatarPixmap(userInfo.avatar);
        QIcon avatarIcon(avatarPixmap.scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        ui->avatarButton->setIcon(avatarIcon);
        ui->avatarButton->setIconSize(QSize(36, 36));
    }
    
    // 强制刷新UI组件，确保立即显示最新信息
    qDebug() << "[主窗口] 强制刷新UI组件";
    ui->nicknameLabel->update();
    ui->usernameLabel->update();
    ui->avatarButton->update();
    
    qDebug() << "[主窗口] 用户信息更新完成，所有组件已刷新";
}

void MainWindow::onContactListItemClicked(QListWidgetItem *item)
{
    // 获取用户名数据
    QString username = item->data(Qt::UserRole).toString();
    
    // 检查是否为空状态项（没有设置用户名数据）
    if (username.isEmpty()) {
        // 空状态项，不处理点击事件
        return;
    }
    
    qDebug() << "[主窗口] 联系人列表项被点击: " << username;
    
    // 从登录服务获取联系人用户信息
    QList<UserInfo> contacts = m_loginService->getContactList();
    for (const UserInfo& contact : contacts) {
        if (contact.username == username) {
            // 打开聊天窗口
            openChatWindow(contact);
            break;
        }
    }
}

void MainWindow::openChatWindow(const UserInfo& contactUser)
{
    qDebug() << "[主窗口] 打开聊天窗口: " << contactUser.username;
    
    // 检查聊天窗口是否已经存在
    if (m_chatWindows.contains(contactUser.username)) {
        // 聊天窗口已存在，将其激活
        ChatWindow* existingWindow = m_chatWindows[contactUser.username];
        existingWindow->show();
        existingWindow->raise();
        existingWindow->activateWindow();
        qDebug() << "[主窗口] 聊天窗口已存在，激活现有窗口";
        return;
    }
    
    // 创建新的聊天窗口
    auto loginService = LoginServiceFactory::createLoginService();
    ChatWindow* chatWindow = new ChatWindow(std::move(loginService), contactUser, this);
    m_chatWindows[contactUser.username] = chatWindow;
    
    // 连接信号槽
    connect(chatWindow, &ChatWindow::chatWindowClosed, this, &MainWindow::onChatWindowClosed);
    connect(chatWindow, &ChatWindow::messageSent, this, &MainWindow::onMessageSent);
    
    // 显示聊天窗口并置顶
    chatWindow->show();
    chatWindow->raise();
    chatWindow->activateWindow();
    qDebug() << "[主窗口] 创建并显示新的聊天窗口，已置顶";
}

void MainWindow::onChatWindowClosed(const QString& username)
{
    qDebug() << "[主窗口] 聊天窗口关闭: " << username;
    
    // 检查聊天窗口是否存在
    if (m_chatWindows.contains(username)) {
        // 获取聊天窗口指针
        ChatWindow* chatWindow = m_chatWindows[username];
        
        // 先从映射表中移除，避免删除过程中出现问题导致映射表残留无效指针
        m_chatWindows.remove(username);
        
        // 断开信号槽连接
        chatWindow->disconnect();
        
        // 删除聊天窗口
        delete chatWindow;
        
        qDebug() << "[主窗口] 清理聊天窗口资源";
    }
}

void MainWindow::onMessageSent(const Message& message)
{
    qDebug() << "[主窗口] 消息发送成功: " << message.content;
    
    // 这里可以添加消息发送成功后的处理逻辑
    // 例如：更新消息列表、显示发送状态等
}

void MainWindow::handleReceivedMessage(const Message& message)
{
    qDebug() << "[主窗口] 收到消息: " << message.content << " 来自: " << message.senderUsername;
    
    // 检查聊天窗口是否已经存在
    if (m_chatWindows.contains(message.senderUsername)) {
        // 聊天窗口已存在，直接发送消息
        ChatWindow* existingWindow = m_chatWindows[message.senderUsername];
        existingWindow->receiveMessage(message);
    } else {
        // 聊天窗口不存在，从登录服务获取联系人信息，然后创建聊天窗口
        QList<UserInfo> contacts = m_loginService->getContactList();
        for (const UserInfo& contact : contacts) {
            if (contact.username == message.senderUsername) {
                // 创建并显示聊天窗口
                auto loginService = LoginServiceFactory::createLoginService();
                ChatWindow* chatWindow = new ChatWindow(std::move(loginService), contact, this);
                
                // 连接信号槽
                connect(chatWindow, &ChatWindow::chatWindowClosed, this, &MainWindow::onChatWindowClosed);
                connect(chatWindow, &ChatWindow::messageSent, this, &MainWindow::onMessageSent);
                
                // 接收消息
                chatWindow->receiveMessage(message);
                
                // 显示聊天窗口
                chatWindow->show();
                
                // 添加到映射表
                m_chatWindows[message.senderUsername] = chatWindow;
                
                qDebug() << "[主窗口] 创建新聊天窗口并接收消息";
                break;
            }
        }
    }
    
    // 更新主界面消息列表
    updateMessageList(message);
}

void MainWindow::updateMessageList(const Message& message)
{
    // 只处理发送给自己的消息
    if (message.receiverUsername != m_currentUsername) {
        return;
    }
    
    QListWidget* messageList = ui->messageList;
    
    // 检查是否是空状态项
    if (messageList->count() > 0) {
        QListWidgetItem* firstItem = messageList->item(0);
        if (firstItem && firstItem->text() == "怎么没人给我发消息！") {
            // 清空空状态项
            delete messageList->takeItem(0);
        }
    }
    
    // 查找对应发送者的消息项
    QListWidgetItem* targetItem = nullptr;
    int targetRow = -1;
    for (int i = 0; i < messageList->count(); i++) {
        QListWidgetItem* item = messageList->item(i);
        if (item && item->data(Qt::UserRole).toString() == message.senderUsername) {
            targetItem = item;
            targetRow = i;
            break;
        }
    }
    
    // 从登录服务获取联系人信息，获取完整的发送者昵称和用户名
    QList<UserInfo> contacts = m_loginService->getContactList();
    QString senderName = message.senderUsername;
    QString senderUsername = message.senderUsername;
    
    for (const UserInfo& contact : contacts) {
        if (contact.username == message.senderUsername) {
            senderName = contact.nickname.isEmpty() ? contact.username : contact.nickname;
            senderUsername = contact.username;
            break;
        }
    }
    
    // 构建显示文本
    QString displayText = QString("%1 (%2): %3").arg(senderName).arg(senderUsername).arg(message.content);
    
    if (!targetItem) {
        // 创建新消息项
        targetItem = new QListWidgetItem(displayText, messageList);
        targetItem->setData(Qt::UserRole, message.senderUsername);
        targetItem->setSizeHint(QSize(0, 50));
    } else {
        // 更新现有消息项的文本
        targetItem->setText(displayText);
        
        // 移除现有项
        messageList->takeItem(targetRow);
        
        // 重新添加到列表顶部
        messageList->insertItem(0, targetItem);
    }
    
    // 设置新消息样式：红色粗体
    QFont font = targetItem->font();
    font.setBold(true);
    targetItem->setFont(font);
    targetItem->setTextColor(Qt::red);
    
    // 确保消息列表更新
    messageList->update();
    qDebug() << "[主窗口] 消息列表已更新，消息项已置顶并标红";    
}

