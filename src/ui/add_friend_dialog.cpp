#include "ui/add_friend_dialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QFormLayout>
#include <QTabWidget>
#include <QListWidget>
#include <QDebug>

/**
 * @brief 添加好友对话框构造函数
 * @param loginService 登录服务指针
 * @param parent 父窗口指针
 */
AddFriendDialog::AddFriendDialog(std::shared_ptr<ILoginService> loginService, QWidget *parent)
    : QDialog(parent),
      m_loginService(loginService)
{
    // 设置窗口标题
    setWindowTitle(tr("添加好友 & 处理请求"));
    
    // 设置窗口大小
    resize(500, 400);
    
    // 设置窗口为非模态
    setModal(false);
    
    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // 创建标签页控件
    QTabWidget *tabWidget = new QTabWidget(this);
    tabWidget->setObjectName("tabWidget");
    
    // 创建添加好友标签页
    QWidget *addFriendTab = new QWidget();
    QVBoxLayout *addFriendLayout = new QVBoxLayout(addFriendTab);
    
    // 创建表单布局
    QFormLayout *formLayout = new QFormLayout();
    
    // 添加用户名输入框
    QLabel *usernameLabel = new QLabel(tr("好友用户名:"), this);
    QLineEdit *usernameEdit = new QLineEdit(this);
    usernameEdit->setObjectName("usernameLineEdit");
    formLayout->addRow(usernameLabel, usernameEdit);
    
    // 添加消息输入框
    QLabel *messageLabel = new QLabel(tr("附加消息:"), this);
    QLineEdit *messageEdit = new QLineEdit(this);
    messageEdit->setObjectName("messageLineEdit");
    formLayout->addRow(messageLabel, messageEdit);
    
    // 添加表单到添加好友布局
    addFriendLayout->addLayout(formLayout);
    
    // 创建添加好友按钮布局
    QHBoxLayout *addFriendButtonLayout = new QHBoxLayout();
    
    // 添加发送按钮
    QPushButton *sendButton = new QPushButton(tr("发送请求"), this);
    sendButton->setObjectName("sendButton");
    addFriendButtonLayout->addWidget(sendButton);
    
    // 添加取消按钮
    QPushButton *cancelButton = new QPushButton(tr("取消"), this);
    cancelButton->setObjectName("cancelButton");
    addFriendButtonLayout->addWidget(cancelButton);
    
    // 添加按钮布局到添加好友布局
    addFriendLayout->addLayout(addFriendButtonLayout);
    
    // 创建处理好友请求标签页
    QWidget *handleRequestsTab = new QWidget();
    QVBoxLayout *handleRequestsLayout = new QVBoxLayout(handleRequestsTab);
    
    // 创建标题标签
    QLabel *titleLabel = new QLabel(tr("待处理好友请求"), this);
    titleLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    handleRequestsLayout->addWidget(titleLabel);
    

    
    // 创建请求列表
    QListWidget *requestList = new QListWidget(this);
    requestList->setObjectName("requestList");
    requestList->setSelectionMode(QAbstractItemView::SingleSelection);
    handleRequestsLayout->addWidget(requestList);
    
    // 创建按钮布局
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    // 添加同意按钮
    QPushButton *acceptButton = new QPushButton(tr("同意"), this);
    acceptButton->setObjectName("acceptButton");
    acceptButton->setEnabled(false);
    buttonLayout->addWidget(acceptButton);
    
    // 添加拒绝按钮
    QPushButton *rejectButton = new QPushButton(tr("拒绝"), this);
    rejectButton->setObjectName("rejectButton");
    rejectButton->setEnabled(false);
    buttonLayout->addWidget(rejectButton);
    
    // 添加关闭按钮
    QPushButton *closeButton = new QPushButton(tr("关闭"), this);
    closeButton->setObjectName("closeButton");
    buttonLayout->addWidget(closeButton);
    
    // 添加按钮布局到处理好友请求布局
    handleRequestsLayout->addLayout(buttonLayout);
    
    // 添加标签页到标签页控件
    tabWidget->addTab(addFriendTab, tr("添加好友"));
    tabWidget->addTab(handleRequestsTab, tr("处理请求"));
    
    // 添加标签页控件到主布局
    mainLayout->addWidget(tabWidget);
    
    // 连接信号和槽
    connect(sendButton, &QPushButton::clicked, this, &AddFriendDialog::on_sendButton_clicked);
    connect(cancelButton, &QPushButton::clicked, this, &AddFriendDialog::on_cancelButton_clicked);
    connect(closeButton, &QPushButton::clicked, this, &AddFriendDialog::on_cancelButton_clicked);
    connect(requestList, &QListWidget::itemClicked, this, &AddFriendDialog::on_requestList_itemClicked);
    connect(acceptButton, &QPushButton::clicked, this, &AddFriendDialog::on_acceptButton_clicked);
    connect(rejectButton, &QPushButton::clicked, this, &AddFriendDialog::on_rejectButton_clicked);
    connect(tabWidget, &QTabWidget::currentChanged, this, &AddFriendDialog::on_tabWidget_currentChanged);
}

/**
 * @brief 添加好友对话框析构函数
 */
AddFriendDialog::~AddFriendDialog()
{
}

/**
 * @brief 发送按钮点击事件处理
 */
void AddFriendDialog::on_sendButton_clicked()
{
    // 获取用户名输入框
    QLineEdit *usernameEdit = findChild<QLineEdit*>("usernameLineEdit");
    if (!usernameEdit) {
        QMessageBox::warning(this, tr("错误"), tr("无法获取用户名输入框"));
        return;
    }
    
    // 获取消息输入框
    QLineEdit *messageEdit = findChild<QLineEdit*>("messageLineEdit");
    if (!messageEdit) {
        QMessageBox::warning(this, tr("错误"), tr("无法获取消息输入框"));
        return;
    }
    
    // 获取用户名和消息
    QString username = usernameEdit->text().trimmed();
    QString message = messageEdit->text().trimmed();
    
    // 验证用户名
    if (username.isEmpty()) {
        QMessageBox::warning(this, tr("添加好友"), tr("用户名不能为空"));
        usernameEdit->setFocus();
        return;
    }
    
    // 发送好友请求
    ILoginService::SendFriendRequestResult result = m_loginService->sendFriendRequest(username);
    
    if (result == ILoginService::SendFriendRequestResult::SUCCESS) {
        QMessageBox::information(this, tr("添加好友"), tr("好友请求已发送，等待对方确认"));
        
        // 发送请求发送完成信号
        emit requestSent(true, tr("好友请求已发送"));
        
        // 清空输入框
        usernameEdit->clear();
        messageEdit->clear();
        
        // 保持窗口打开，允许继续添加好友
    } else {
        QString errorMessage;
        switch (result) {
        case ILoginService::SendFriendRequestResult::USER_NOT_FOUND:
            errorMessage = tr("发送好友请求失败：用户不存在或状态异常");
            break;
        case ILoginService::SendFriendRequestResult::ALREADY_CONTACT:
            errorMessage = tr("发送好友请求失败：你们已经是好友了");
            break;
        case ILoginService::SendFriendRequestResult::ALREADY_REQUESTED:
            errorMessage = tr("发送好友请求失败：已经发送过好友请求");
            break;
        case ILoginService::SendFriendRequestResult::CANNOT_ADD_SELF:
            errorMessage = tr("发送好友请求失败：不能添加自己为好友");
            break;
        case ILoginService::SendFriendRequestResult::INVALID_USERNAME:
            errorMessage = tr("发送好友请求失败：用户名不能为空");
            break;
        case ILoginService::SendFriendRequestResult::NOT_LOGGED_IN:
            errorMessage = tr("发送好友请求失败：用户未登录或用户ID无效");
            break;
        case ILoginService::SendFriendRequestResult::DATABASE_ERROR:
            errorMessage = tr("发送好友请求失败：数据库错误");
            break;
        case ILoginService::SendFriendRequestResult::REDIS_ERROR:
            errorMessage = tr("发送好友请求失败：Redis错误");
            break;
        default:
            errorMessage = tr("发送好友请求失败：未知错误");
            break;
        }
        
        QMessageBox::warning(this, tr("添加好友"), errorMessage);
        
        // 发送请求发送完成信号
        emit requestSent(false, errorMessage);
    }
}

/**
 * @brief 取消按钮点击事件处理
 */
void AddFriendDialog::on_cancelButton_clicked()
{
    // 关闭对话框
    close();
}

/**
 * @brief 加载好友请求列表
 */
void AddFriendDialog::loadFriendRequests()
{
    // 获取请求列表
    QListWidget *requestList = findChild<QListWidget*>("requestList");
    if (!requestList) {
        QMessageBox::warning(this, tr("错误"), tr("无法获取请求列表"));
        return;
    }
    
    // 清空列表
    requestList->clear();
    m_friendRequests.clear();
    
    // 获取待处理的好友请求
    QList<FriendRequest> requests = m_loginService->getPendingFriendRequests();
    
    // 输出日志
    qDebug() << "[好友请求] 加载好友请求列表，共" << requests.size() << "条待处理请求";
    
    if (requests.isEmpty()) {
        // 添加提示信息
        QListWidgetItem *item = new QListWidgetItem(tr("没有待处理的好友请求"));
        item->setFlags(item->flags() & ~Qt::ItemIsEnabled);
        requestList->addItem(item);
        
        // 禁用按钮
        QPushButton *acceptButton = findChild<QPushButton*>("acceptButton");
        QPushButton *rejectButton = findChild<QPushButton*>("rejectButton");
        if (acceptButton) acceptButton->setEnabled(false);
        if (rejectButton) rejectButton->setEnabled(false);
        
        qDebug() << "[好友请求] 当前没有待处理的好友请求";
    } else {
        // 添加请求到列表
        m_friendRequests.reserve(requests.size());
        for (const FriendRequest &request : requests) {
            QString itemText = QString("%1 (%2)\n请求时间：%3")
                              .arg(request.sender.nickname)
                              .arg(request.sender.username)
                              .arg(request.createdAt.toString("yyyy-MM-dd HH:mm:ss"));
            QListWidgetItem *item = new QListWidgetItem(itemText);
            requestList->addItem(item);
            m_friendRequests.push_back(request);
            
            // 输出每条请求的详细信息
            qDebug() << "[好友请求] 请求ID: " << request.id;
            qDebug() << "[好友请求] 发送者昵称: " << request.sender.nickname;
            qDebug() << "[好友请求] 发送者用户名: " << request.sender.username;
            qDebug() << "[好友请求] 请求时间: " << request.createdAt.toString("yyyy-MM-dd HH:mm:ss");
        }
        
        // 禁用按钮，直到选择了列表项
        QPushButton *acceptButton = findChild<QPushButton*>("acceptButton");
        QPushButton *rejectButton = findChild<QPushButton*>("rejectButton");
        if (acceptButton) acceptButton->setEnabled(false);
        if (rejectButton) rejectButton->setEnabled(false);
        
        qDebug() << "[好友请求] 好友请求列表加载完成";
    }
}

/**
 * @brief 请求列表项点击事件处理
 * @param item 选中的列表项
 */
void AddFriendDialog::on_requestList_itemClicked(QListWidgetItem *item)
{
    Q_UNUSED(item);
    // 启用按钮
    QPushButton *acceptButton = findChild<QPushButton*>("acceptButton");
    QPushButton *rejectButton = findChild<QPushButton*>("rejectButton");
    if (acceptButton) acceptButton->setEnabled(true);
    if (rejectButton) rejectButton->setEnabled(true);
}

/**
 * @brief 获取选中的好友请求
 * @return 选中的好友请求
 */
FriendRequest AddFriendDialog::getSelectedRequest() const
{
    QListWidget *requestList = findChild<QListWidget*>("requestList");
    if (!requestList) {
        return FriendRequest();
    }
    
    int selectedIndex = requestList->currentRow();
    if (selectedIndex < 0 || static_cast<size_t>(selectedIndex) >= m_friendRequests.size()) {
        return FriendRequest();
    }
    
    return m_friendRequests[selectedIndex];
}

/**
 * @brief 同意按钮点击事件处理
 */
void AddFriendDialog::on_acceptButton_clicked()
{
    // 获取选中的请求
    FriendRequest selectedRequest = getSelectedRequest();
    if (selectedRequest.id == 0) {
        QMessageBox::warning(this, tr("错误"), tr("请先选择一个好友请求"));
        return;
    }
    
    // 确认操作
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, tr("确认操作"),
                                 tr("确定要同意 %1 的好友请求吗？").arg(selectedRequest.sender.nickname),
                                 QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        // 处理好友请求
        bool success = m_loginService->handleFriendRequest(selectedRequest.id, FriendRequestStatus::ACCEPTED);
        
        if (success) {
            QMessageBox::information(this, tr("操作成功"),
                                    tr("已成功同意 %1 的好友请求，你们现在是好友了！").arg(selectedRequest.sender.nickname));
            
            // 发送请求处理完成信号
            emit requestHandled(true, tr("已同意好友请求"));
            
            // 刷新列表
            loadFriendRequests();
        } else {
            QMessageBox::warning(this, tr("操作失败"), tr("同意好友请求失败，请稍后重试"));
            
            // 发送请求处理完成信号
            emit requestHandled(false, tr("同意好友请求失败"));
        }
    }
}

/**
 * @brief 拒绝按钮点击事件处理
 */
void AddFriendDialog::on_rejectButton_clicked()
{
    // 获取选中的请求
    FriendRequest selectedRequest = getSelectedRequest();
    if (selectedRequest.id == 0) {
        QMessageBox::warning(this, tr("错误"), tr("请先选择一个好友请求"));
        return;
    }
    
    // 确认操作
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, tr("确认操作"),
                                 tr("确定要拒绝 %1 的好友请求吗？").arg(selectedRequest.sender.nickname),
                                 QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        // 处理好友请求
        bool success = m_loginService->handleFriendRequest(selectedRequest.id, FriendRequestStatus::REJECTED);
        
        if (success) {
            QMessageBox::information(this, tr("操作成功"),
                                    tr("已成功拒绝 %1 的好友请求").arg(selectedRequest.sender.nickname));
            
            // 发送请求处理完成信号
            emit requestHandled(true, tr("已拒绝好友请求"));
            
            // 刷新列表
            loadFriendRequests();
        } else {
            QMessageBox::warning(this, tr("操作失败"), tr("拒绝好友请求失败，请稍后重试"));
            
            // 发送请求处理完成信号
            emit requestHandled(false, tr("拒绝好友请求失败"));
        }
    }
}

/**
 * @brief 公共刷新方法，供外部调用
 */
void AddFriendDialog::refreshRequests()
{
    // 加载好友请求列表
    loadFriendRequests();
    qDebug() << "[好友请求] 好友请求列表已刷新";
}

/**
 * @brief 标签页切换事件处理
 * @param index 新的标签页索引
 */
void AddFriendDialog::on_tabWidget_currentChanged(int index)
{
    // 如果切换到处理请求标签页，加载好友请求列表
    if (index == 1) {
        loadFriendRequests();
    }
}
