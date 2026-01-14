# 主窗口界面设计文档（更新版）

## 1. 界面概述
- **目的**：聊天应用的主界面，提供消息和联系人管理功能
- **主要功能**：
  - 消息列表显示
  - 联系人列表显示
  - 用户头像和用户管理入口
  - 添加好友功能
  - 好友请求处理功能
- **设计风格**：简洁、现代、高效
- **布局特点**：顶部用户信息栏+左侧功能区（添加好友、联系人列表）+右侧消息列表

## 2. 布局结构
```
┌─────────────────────────────────────────────────────────────────────────────┐
│  ┌─────┐  ┌───────────────────────────────────────────────────────────────┐ │
│  │ 头像│  │                         用户名                                │ │
│  └─────┘  └───────────────────────────────────────────────────────────────┘ │
│                                                                             │
│  ┌───────────────────────────────────┐  ┌─────────────────────────────────┐ │
│  │                                   │  │                                 │ │
│  │    + 添加好友按钮                │  │                                 │ │
│  │                                   │  │                                 │ │
│  │   ──────────────────────────────  │  │                                 │ │
│  │                                   │  │                                 │ │
│  │      联系人列表                   │  │        消息列表                 │ │
│  │                                   │  │                                 │ │
│  │                                   │  │                                 │ │
│  │                                   │  │                                 │ │
│  │                                   │  │                                 │ │
│  │                                   │  │                                 │ │
│  └───────────────────────────────────┘  └─────────────────────────────────┘ │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

## 3. 颜色方案
| 元素类型 | 颜色值 | 用途 |
|---------|-------|------|
| 主色调 | `#007acc` | 按钮、标题、强调元素 |
| 背景色 | `#f5f5f5` | 窗口背景 |
| 内容背景 | `#ffffff` | 内容显示区域 |
| 边框色 | `#e0e0e0` | 分隔线、边框 |
| 文本色 | `#333333` | 主要文本 |
| 次要文本 | `#666666` | 辅助文本、时间戳 |
| 链接文本 | `#007acc` | 可点击文本 |
| 列表项选中 | `#007acc` | 选中的列表项 |
| 新请求提示 | `#ff4444` | 有待处理好友请求时的按钮颜色 |

## 4. 控件样式设计

### 4.1 主窗口
- 尺寸：`800px × 600px`
- 背景色：`#f5f5f5`
- 最小尺寸：`600px × 400px`

### 4.2 顶部导航栏
- 高度：`60px`
- 背景色：`#ffffff`
- 边框：底部 `1px solid #e0e0e0`
- 布局：水平布局，左侧对齐，包含头像和用户名

### 4.3 用户头像
- 位置：顶部导航栏左侧
- 尺寸：`40px × 40px`
- 形状：圆形
- 背景色：`#007acc`（默认头像颜色）
- 边框：`2px solid #ffffff`
- 阴影：`0 2px 4px rgba(0, 0, 0, 0.15)`
- 悬停效果：轻微放大并显示阴影
- 功能：点击后进入用户管理界面
- 提示信息：显示当前用户名

### 4.4 用户名显示
- 位置：头像右侧
- 字体：`Arial, sans-serif`
- 字号：`16px`
- 颜色：`#333333`
- 布局：居中对齐，与头像在同一行

### 4.5 左侧面板
- 宽度：`200px`
- 背景色：`#ffffff`
- 边框：右侧 `1px solid #e0e0e0`
- 布局：垂直布局，包含添加联系人按钮和联系人列表

### 4.6 添加好友按钮
- 位置：左侧面板顶部
- 尺寸：自适应宽度，`40px` 高度
- 背景色：`#ffffff`
- 文字："+ 添加好友"
- 图标："+"符号
- 边框：`1px solid #e0e0e0`
- 圆角：`4px`
- 悬停效果：背景色变为 `#f5f5f5`
- 功能：点击弹出添加好友对话框

### 4.7 联系人列表
- 位置：添加好友按钮下方
- 宽度：自适应（占据左侧面板剩余空间）
- 高度：自适应（占据左侧面板剩余空间）
- 背景色：`#ffffff`
- 布局：垂直填充左侧面板剩余高度
- 滚动条：垂直滚动条（需要时显示）
- 分隔线：添加好友按钮与联系人列表之间有一条水平分隔线

### 4.8 右侧消息列表区域
- 宽度：自适应（占据剩余空间）
- 背景色：`#ffffff`
- 布局：垂直填充整个窗口高度
- 功能：显示消息列表

### 4.9 列表显示
- 字体：`Arial, sans-serif`
- 字号：`14px`
- 行间距：`1.5`

### 4.10 列表项
- 高度：`50px`
- 背景色：`#ffffff`
- 边框：底部 `1px solid #eee`
- 选中状态：背景色变为 `#007acc`，文字颜色变为 `#ffffff`
- 悬停状态：背景色变为 `#f5f5f5`

### 4.11 空状态提示
- 文字：`16px`，`#bbb`
- 对齐：居中
- 消息列表空状态："怎么没人给我发消息！"
- 联系人列表空状态："快去找新的朋友吧~"

## 5. 交互效果

### 5.1 添加好友
- 点击左侧面板顶部的"+ 添加好友"按钮
- 弹出输入对话框，让用户输入好友用户名
- 发送好友请求成功后显示提示消息
- 自动更新联系人列表

### 5.2 好友请求处理
- 当有待处理的好友请求时，添加好友按钮会变为红色，以提醒用户
- 点击添加好友按钮，会显示待处理的好友请求列表
- 用户可以选择同意或拒绝好友请求
- 处理结果显示提示消息
- 自动更新好友请求数量和联系人列表

### 5.3 列表交互
- 点击右侧消息列表项，进入对应聊天界面
- 点击左侧联系人列表项，进入对应联系人聊天界面
- 列表项支持右键菜单（删除、查看详情等）
- 滚动时平滑滚动

### 5.4 动画效果
- 窗口打开/关闭时的淡入淡出
- 按钮悬停时的颜色过渡
- 列表项选中时的高亮效果
- 用户头像悬停时的轻微放大动画
- 用户头像点击时的进入动画

### 5.5 用户头像交互
- 悬停效果：显示当前用户名和头像放大
- 点击效果：进入用户管理界面
- 右键效果：显示快捷菜单（退出登录、修改密码等）

### 5.6 用户管理界面
- 入口：点击左上角用户头像
- 布局：简洁的卡片式布局
- 功能：
  - 显示用户基本信息（头像、用户名、昵称）
  - 修改个人资料
  - 修改密码
  - 隐私设置
  - 退出登录
- 设计风格：与主界面保持一致，简洁现代

## 6. 响应式设计
- 支持不同屏幕尺寸
- 小屏幕设备上自动调整布局
- 确保在高DPI屏幕上显示清晰

## 7. 可访问性考虑
- 支持键盘导航
- 支持屏幕阅读器
- 足够的颜色对比度
- 清晰的视觉反馈
- 支持快捷键操作

## 8. 功能模块划分

### 8.1 顶部导航模块
- 用户头像：显示当前用户信息，点击进入用户管理界面
- 用户名显示：显示当前用户名

### 8.2 左侧面板模块
- 添加好友按钮：发送新好友请求，显示待处理好友请求
- 联系人列表：显示所有联系人

### 8.3 右侧内容模块
- 消息列表：显示最近聊天记录
- 聊天界面：显示与特定联系人的聊天内容

## 9. 状态管理
- 当前选中的联系人列表项
- 当前选中的消息列表项
- 聊天历史记录缓存
- 联系人信息缓存

## 10. 性能优化
- 列表项懒加载
- 消息历史记录分页加载
- 避免不必要的重绘

## 11. 安全性考虑
- 防止XSS攻击
- 消息内容加密
- 安全的网络传输
- 权限控制

## 12. 技术实现

### 12.1 主窗口初始化
```cpp
MainWindow::MainWindow(std::unique_ptr<ILoginService> loginService, const QString &username, QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    m_currentUsername(username),
    m_loginService(std::move(loginService)),
    m_redisManager(std::make_unique<RedisManager>(this))
{
    ui->setupUi(this);
    initUI();
    
    // 使用QTimer延迟执行耗时操作，避免阻塞主线程
    QTimer::singleShot(100, this, [this]() {
        // 初始化Redis
        initRedis();
        
        // 加载初始数据
        loadMessageList();
        loadContactList();
        updateFriendRequestCount();
    });
}
```

### 12.2 Redis初始化
```cpp
void MainWindow::initRedis()
{
    try {
        // 连接到Redis服务器
        bool success = m_redisManager->connectToRedis("127.0.0.1", 6379, "111");
        if (success) {
            qDebug() << "Redis连接成功";
            
            // 获取当前用户ID
            UserInfo currentUser = m_loginService->getCurrentUser();
            int userId = currentUser.userId;
            
            if (userId > 0) {
                // 订阅当前用户的专属频道
                QString channel = QString("chat:user:%1").arg(userId);
                if (m_redisManager->subscribeChannel(channel)) {
                    qDebug() << "订阅频道成功:" << channel;
                } else {
                    qDebug() << "订阅频道失败:" << m_redisManager->getLastError();
                }
                
                // 连接Redis消息信号
                connect(m_redisManager.get(), &RedisManager::messageReceived, this, &MainWindow::handleRedisMessage, Qt::QueuedConnection);
                connect(m_redisManager.get(), &RedisManager::connectionError, this, [this](const QString &error) {
                    qDebug() << "Redis连接错误:" << error;
                }, Qt::QueuedConnection);
            } else {
                qDebug() << "Redis初始化失败: 用户ID无效";
            }
        } else {
            qDebug() << "Redis连接失败:" << m_redisManager->getLastError();
        }
    } catch (const std::exception &e) {
        qDebug() << "Redis初始化异常:" << e.what();
    } catch (...) {
        qDebug() << "Redis初始化未知异常";
    }
}
```

### 12.3 加载联系人列表
```cpp
void MainWindow::loadContactList()
{
    ui->contactList->clear();
    
    // 从登录服务获取联系人列表
    QList<UserInfo> contacts = m_loginService->getContactList();
    
    if (contacts.isEmpty()) {
        // 没有联系人时，显示空状态
        QListWidgetItem *emptyItem = new QListWidgetItem("快去找新的朋友吧~", ui->contactList);
        emptyItem->setSizeHint(QSize(0, 50));
        // 设置空状态项不可被选中不可被点击
        emptyItem->setFlags(emptyItem->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEnabled);
        ui->contactList->addItem(emptyItem);
    } else {
        // 有联系人时显示联系人列表
        for (const UserInfo &contact : contacts) {
            QListWidgetItem *item = new QListWidgetItem(contact.nickname, ui->contactList);
            item->setData(Qt::UserRole, contact.username);
            item->setSizeHint(QSize(0, 50));
            ui->contactList->addItem(item);
        }
    }
}
```

### 12.4 处理Redis消息
```cpp
void MainWindow::handleRedisMessage(const QString &channel, const QJsonObject &message)
{
    qDebug() << "收到Redis消息 - 频道:" << channel << "消息:" << QJsonDocument(message).toJson(QJsonDocument::Compact);
    
    // 检查消息类型
    QString messageType = message["type"].toString();
    if (messageType == "friend_request") {
        // 收到好友请求，立即更新按钮状态
        updateFriendRequestCount();
        qDebug() << "收到好友请求，更新按钮状态";
    } else if (messageType == "friend_request_response") {
        // 收到好友请求处理结果，可以根据需要更新界面
        updateFriendRequestCount();
        qDebug() << "收到好友请求处理结果，更新按钮状态";
    }
}
```

## 13. 版本历史
| 版本 | 日期 | 描述 |
|------|------|------|
| 1.0 | 2023-06-15 | 初始版本，包含基本设计 |
| 1.1 | 2023-06-20 | 更新布局结构和交互效果 |
| 1.2 | 2023-06-25 | 完善功能模块划分和技术实现 |
| 1.3 | 2024-01-08 | 基于实际代码更新设计文档，移除双击头像功能 |
