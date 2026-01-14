#include <QApplication>
#include <QTranslator>
#include <QLocale>
#include <QLibraryInfo>
#include <QMetaType>
#include "ui/login.h"
#include "models/user_model.h"
#include <memory>

/**
 * @brief 主函数，应用程序的入口点
 * @param argc 命令行参数数量
 * @param argv 命令行参数数组
 * @return 应用程序退出码
 */
int main(int argc, char *argv[])
{
    // 创建QT应用程序对象
    QApplication app(argc, argv);
    
    // 注册UserInfo类型，以便在信号槽中跨线程传递
    qRegisterMetaType<UserInfo>("UserInfo");
    
    // 注册Message类型，以便在信号槽中跨线程传递
    qRegisterMetaType<Message>("Message");
    qRegisterMetaType<MessageType>("MessageType");
    qRegisterMetaType<MessageStatus>("MessageStatus");
    
    // 设置应用程序基本信息
    app.setApplicationName("Chat Application");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("ChatAppOrg");
    app.setOrganizationDomain("chatapp.example.com");
    
    // 设置应用程序语言为中文
    QLocale::setDefault(QLocale(QLocale::Chinese, QLocale::China));
    
    // 创建并加载中文翻译
    QTranslator translator;
    if (translator.load("qt_zh_CN.qm", QLibraryInfo::location(QLibraryInfo::TranslationsPath))) {
        app.installTranslator(&translator);
    }
    
    // 使用智能指针管理登录窗口
    std::unique_ptr<LoginWindow> loginWindow = std::make_unique<LoginWindow>();
    
    // 显示登录窗口
    loginWindow->show();
    
    // 运行应用程序事件循环
    return app.exec();
}
