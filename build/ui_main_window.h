/********************************************************************************
** Form generated from reading UI file 'main_window.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAIN_WINDOW_H
#define UI_MAIN_WINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *mainLayout;
    QFrame *topPanel;
    QHBoxLayout *topLayout;
    QPushButton *avatarButton;
    QVBoxLayout *userInfoLayout;
    QLabel *nicknameLabel;
    QLabel *usernameLabel;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *contentLayout;
    QFrame *leftPanel;
    QVBoxLayout *leftLayout;
    QPushButton *addFriendButton;
    QFrame *dividerFrame1;
    QListWidget *contactList;
    QFrame *contentPanel;
    QVBoxLayout *contentPanelLayout;
    QListWidget *messageList;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(800, 600);
        MainWindow->setStyleSheet(QString::fromUtf8("\n"
"QMainWindow {\n"
"    background-color: #f5f5f5;\n"
"}\n"
"\n"
"QWidget {\n"
"    font-family: Arial, sans-serif;\n"
"}\n"
"\n"
"#leftPanel {\n"
"    background-color: white;\n"
"    border-right: 1px solid #e0e0e0;\n"
"    min-width: 200px;\n"
"    max-width: 200px;\n"
"}\n"
"\n"
"#contentPanel {\n"
"    background-color: white;\n"
"    border: none;\n"
"}\n"
"\n"
"QListWidget {\n"
"    background-color: white;\n"
"    border: none;\n"
"}\n"
"\n"
"QListWidget::item {\n"
"    height: 50px;\n"
"    padding: 12px 15px;\n"
"    border-bottom: 1px solid #eee;\n"
"}\n"
"\n"
"QListWidget::item:selected {\n"
"    background-color: white;\n"
"    color: #333333;\n"
"}\n"
"\n"
"QListWidget::item:hover {\n"
"    background-color: #f5f5f5;\n"
"}\n"
"\n"
"#emptyLabel {\n"
"    font-size: 16px;\n"
"    color: #bbb;\n"
"    qproperty-alignment: AlignCenter;\n"
"}\n"
"\n"
"#addContactButton {\n"
"    background-color: #ffffff;\n"
"    color: #333333;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 4px;\n"
"   "
                        " padding: 8px 16px;\n"
"    margin: 8px;\n"
"}\n"
"\n"
"#addContactButton:hover {\n"
"    background-color: #f5f5f5;\n"
"}\n"
"   "));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        mainLayout = new QVBoxLayout(centralwidget);
        mainLayout->setSpacing(0);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        topPanel = new QFrame(centralwidget);
        topPanel->setObjectName(QString::fromUtf8("topPanel"));
        topPanel->setFrameShape(QFrame::StyledPanel);
        topPanel->setFrameShadow(QFrame::Raised);
        topPanel->setStyleSheet(QString::fromUtf8("\n"
"QFrame#topPanel {\n"
"    background-color: white;\n"
"    border-bottom: 1px solid #e0e0e0;\n"
"    min-height: 60px;\n"
"    max-height: 60px;\n"
"}\n"
"\n"
"#usernameLabel {\n"
"    font-size: 16px;\n"
"    color: #333333;\n"
"    padding-left: 10px;\n"
"}\n"
"       "));
        topLayout = new QHBoxLayout(topPanel);
        topLayout->setSpacing(0);
        topLayout->setObjectName(QString::fromUtf8("topLayout"));
        topLayout->setContentsMargins(10, -1, -1, -1);
        avatarButton = new QPushButton(topPanel);
        avatarButton->setObjectName(QString::fromUtf8("avatarButton"));
        avatarButton->setStyleSheet(QString::fromUtf8("\n"
"QPushButton#avatarButton {\n"
"    background-color: #007acc;\n"
"    color: white;\n"
"    border: 2px solid white;\n"
"    border-radius: 20px;\n"
"    min-width: 40px;\n"
"    max-width: 40px;\n"
"    min-height: 40px;\n"
"    max-height: 40px;\n"
"}\n"
"\n"
"QPushButton#avatarButton:hover {\n"
"    background-color: #0099ff;\n"
"}\n"
"          "));
        avatarButton->setFlat(true);

        topLayout->addWidget(avatarButton);

        userInfoLayout = new QVBoxLayout();
        userInfoLayout->setSpacing(0);
        userInfoLayout->setObjectName(QString::fromUtf8("userInfoLayout"));
        userInfoLayout->setContentsMargins(0, 0, 0, 0);
        nicknameLabel = new QLabel(topPanel);
        nicknameLabel->setObjectName(QString::fromUtf8("nicknameLabel"));
        nicknameLabel->setStyleSheet(QString::fromUtf8("\n"
"#nicknameLabel {\n"
"    font-size: 16px;\n"
"    font-weight: bold;\n"
"    color: #333333;\n"
"    padding-left: 10px;\n"
"    padding-top: 5px;\n"
"}\n"
"            "));

        userInfoLayout->addWidget(nicknameLabel);

        usernameLabel = new QLabel(topPanel);
        usernameLabel->setObjectName(QString::fromUtf8("usernameLabel"));
        usernameLabel->setStyleSheet(QString::fromUtf8("\n"
"#usernameLabel {\n"
"    font-size: 12px;\n"
"    color: #666666;\n"
"    padding-left: 10px;\n"
"    padding-bottom: 5px;\n"
"}\n"
"            "));

        userInfoLayout->addWidget(usernameLabel);


        topLayout->addLayout(userInfoLayout);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        topLayout->addItem(horizontalSpacer);


        mainLayout->addWidget(topPanel);

        contentLayout = new QHBoxLayout();
        contentLayout->setSpacing(0);
        contentLayout->setObjectName(QString::fromUtf8("contentLayout"));
        leftPanel = new QFrame(centralwidget);
        leftPanel->setObjectName(QString::fromUtf8("leftPanel"));
        leftPanel->setFrameShape(QFrame::StyledPanel);
        leftPanel->setFrameShadow(QFrame::Raised);
        leftLayout = new QVBoxLayout(leftPanel);
        leftLayout->setSpacing(0);
        leftLayout->setObjectName(QString::fromUtf8("leftLayout"));
        leftLayout->setAlignment(Qt::AlignTop);
        addFriendButton = new QPushButton(leftPanel);
        addFriendButton->setObjectName(QString::fromUtf8("addFriendButton"));
        addFriendButton->setStyleSheet(QString::fromUtf8("\n"
"QPushButton#addFriendButton {\n"
"    background-color: #ffffff;\n"
"    color: #333333;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 4px;\n"
"    padding: 8px 16px;\n"
"    margin: 8px;\n"
"}\n"
"\n"
"QPushButton#addFriendButton:hover {\n"
"    background-color: #f5f5f5;\n"
"}\n"
"\n"
"QPushButton#addFriendButton:pressed {\n"
"    background-color: #e0e0e0;\n"
"}\n"
"\n"
"QPushButton#addFriendButton.newRequest {\n"
"    background-color: #ff4444;\n"
"    color: white;\n"
"    border: 1px solid #ff4444;\n"
"}\n"
"\n"
"QPushButton#addFriendButton.newRequest:hover {\n"
"    background-color: #ff6666;\n"
"}\n"
"\n"
"QPushButton#addFriendButton.newRequest:pressed {\n"
"    background-color: #ff2222;\n"
"}\n"
"            "));

        leftLayout->addWidget(addFriendButton);

        dividerFrame1 = new QFrame(leftPanel);
        dividerFrame1->setObjectName(QString::fromUtf8("dividerFrame1"));
        dividerFrame1->setFrameShape(QFrame::HLine);
        dividerFrame1->setFrameShadow(QFrame::Sunken);
        dividerFrame1->setStyleSheet(QString::fromUtf8("background-color: #e0e0e0;"));

        leftLayout->addWidget(dividerFrame1);

        contactList = new QListWidget(leftPanel);
        contactList->setObjectName(QString::fromUtf8("contactList"));
        contactList->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);

        leftLayout->addWidget(contactList);


        contentLayout->addWidget(leftPanel);

        contentPanel = new QFrame(centralwidget);
        contentPanel->setObjectName(QString::fromUtf8("contentPanel"));
        contentPanel->setFrameShape(QFrame::StyledPanel);
        contentPanel->setFrameShadow(QFrame::Raised);
        contentPanelLayout = new QVBoxLayout(contentPanel);
        contentPanelLayout->setSpacing(0);
        contentPanelLayout->setObjectName(QString::fromUtf8("contentPanelLayout"));
        messageList = new QListWidget(contentPanel);
        messageList->setObjectName(QString::fromUtf8("messageList"));

        contentPanelLayout->addWidget(messageList);


        contentLayout->addWidget(contentPanel);


        mainLayout->addLayout(contentLayout);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 800, 25));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);
        QObject::connect(avatarButton, SIGNAL(clicked()), MainWindow, SLOT(on_avatarButton_clicked()));

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\350\201\212\345\244\251\345\272\224\347\224\250", nullptr));
#if QT_CONFIG(tooltip)
        avatarButton->setToolTip(QCoreApplication::translate("MainWindow", "\347\224\250\346\210\267\345\244\264\345\203\217", nullptr));
#endif // QT_CONFIG(tooltip)
        avatarButton->setText(QString());
        nicknameLabel->setText(QCoreApplication::translate("MainWindow", "\346\230\265\347\247\260", nullptr));
        usernameLabel->setText(QCoreApplication::translate("MainWindow", "\347\224\250\346\210\267\345\220\215", nullptr));
#if QT_CONFIG(tooltip)
        addFriendButton->setToolTip(QCoreApplication::translate("MainWindow", "\346\267\273\345\212\240\345\245\275\345\217\213", nullptr));
#endif // QT_CONFIG(tooltip)
        addFriendButton->setText(QCoreApplication::translate("MainWindow", "+ \346\267\273\345\212\240\345\245\275\345\217\213", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAIN_WINDOW_H
