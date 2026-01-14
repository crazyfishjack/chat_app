/********************************************************************************
** Form generated from reading UI file 'chat_window.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHAT_WINDOW_H
#define UI_CHAT_WINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ChatWindow
{
public:
    QWidget *centralWidget;
    QVBoxLayout *verticalLayout;
    QWidget *topBar;
    QHBoxLayout *horizontalLayout_3;
    QLabel *contactAvatarLabel;
    QVBoxLayout *verticalLayout_2;
    QLabel *contactNameLabel;
    QLabel *statusLabel;
    QSpacerItem *horizontalSpacer_2;
    QListWidget *messageListWidget;
    QWidget *inputBar;
    QHBoxLayout *horizontalLayout;
    QTextEdit *messageInputEdit;
    QPushButton *sendButton;

    void setupUi(QMainWindow *ChatWindow)
    {
        if (ChatWindow->objectName().isEmpty())
            ChatWindow->setObjectName(QString::fromUtf8("ChatWindow"));
        ChatWindow->resize(800, 600);
        ChatWindow->setStyleSheet(QString::fromUtf8("\n"
"QMainWindow {\n"
"    background-color: #f5f5f5;\n"
"}\n"
"\n"
"#centralWidget {\n"
"    background-color: white;\n"
"}\n"
"\n"
"#messageListWidget {\n"
"    background-color: white;\n"
"    border: none;\n"
"    padding: 10px;\n"
"    font-family: Arial, sans-serif;\n"
"    font-size: 14px;\n"
"}\n"
"\n"
"#messageInputEdit {\n"
"    border: 1px solid #dcdfe6;\n"
"    border-radius: 20px;\n"
"    padding: 10px 15px;\n"
"    font-size: 14px;\n"
"}\n"
"\n"
"#sendButton {\n"
"    background-color: #409eff;\n"
"    color: white;\n"
"    border: none;\n"
"    border-radius: 20px;\n"
"    padding: 10px 20px;\n"
"    font-size: 14px;\n"
"    min-width: 80px;\n"
"}\n"
"\n"
"#sendButton:hover {\n"
"    background-color: #66b1ff;\n"
"}\n"
"\n"
"#sendButton:pressed {\n"
"    background-color: #3a8ee6;\n"
"}\n"
"\n"
"#topBar {\n"
"    background-color: #409eff;\n"
"    color: white;\n"
"    padding: 10px;\n"
"    border-bottom: 1px solid #3a8ee6;\n"
"}\n"
"\n"
"#contactNameLabel {\n"
"    color: white;\n"
"    font-s"
                        "ize: 16px;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"#statusLabel {\n"
"    color: rgba(255, 255, 255, 0.8);\n"
"    font-size: 12px;\n"
"}\n"
"   "));
        centralWidget = new QWidget(ChatWindow);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        verticalLayout = new QVBoxLayout(centralWidget);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        topBar = new QWidget(centralWidget);
        topBar->setObjectName(QString::fromUtf8("topBar"));
        horizontalLayout_3 = new QHBoxLayout(topBar);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        contactAvatarLabel = new QLabel(topBar);
        contactAvatarLabel->setObjectName(QString::fromUtf8("contactAvatarLabel"));
        contactAvatarLabel->setMinimumSize(QSize(40, 40));
        contactAvatarLabel->setMaximumSize(QSize(40, 40));
        contactAvatarLabel->setStyleSheet(QString::fromUtf8("\n"
"QLabel {\n"
"    background-color: white;\n"
"    border-radius: 20px;\n"
"}\n"
"          "));

        horizontalLayout_3->addWidget(contactAvatarLabel);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        contactNameLabel = new QLabel(topBar);
        contactNameLabel->setObjectName(QString::fromUtf8("contactNameLabel"));

        verticalLayout_2->addWidget(contactNameLabel);

        statusLabel = new QLabel(topBar);
        statusLabel->setObjectName(QString::fromUtf8("statusLabel"));

        verticalLayout_2->addWidget(statusLabel);


        horizontalLayout_3->addLayout(verticalLayout_2);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_2);


        verticalLayout->addWidget(topBar);

        messageListWidget = new QListWidget(centralWidget);
        messageListWidget->setObjectName(QString::fromUtf8("messageListWidget"));
        messageListWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        messageListWidget->setWordWrap(true);
        messageListWidget->setItemAlignment(Qt::AlignLeft|Qt::AlignTop);

        verticalLayout->addWidget(messageListWidget);

        inputBar = new QWidget(centralWidget);
        inputBar->setObjectName(QString::fromUtf8("inputBar"));
        inputBar->setMinimumSize(QSize(0, 80));
        inputBar->setMaximumSize(QSize(16777215, 80));
        horizontalLayout = new QHBoxLayout(inputBar);
        horizontalLayout->setSpacing(10);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(10, 10, 10, 10);
        messageInputEdit = new QTextEdit(inputBar);
        messageInputEdit->setObjectName(QString::fromUtf8("messageInputEdit"));
        messageInputEdit->setMinimumSize(QSize(0, 60));
        messageInputEdit->setMaximumSize(QSize(16777215, 60));
        messageInputEdit->setLineWrapMode(QTextEdit::WidgetWidth);
        messageInputEdit->setTabChangesFocus(true);

        horizontalLayout->addWidget(messageInputEdit);

        sendButton = new QPushButton(inputBar);
        sendButton->setObjectName(QString::fromUtf8("sendButton"));

        horizontalLayout->addWidget(sendButton);


        verticalLayout->addWidget(inputBar);

        ChatWindow->setCentralWidget(centralWidget);

        retranslateUi(ChatWindow);
        QObject::connect(sendButton, SIGNAL(clicked()), ChatWindow, SLOT(on_sendButton_clicked()));
        QObject::connect(messageInputEdit, SIGNAL(textChanged()), ChatWindow, SLOT(on_messageInputEdit_textChanged()));

        QMetaObject::connectSlotsByName(ChatWindow);
    } // setupUi

    void retranslateUi(QMainWindow *ChatWindow)
    {
        ChatWindow->setWindowTitle(QCoreApplication::translate("ChatWindow", "\350\201\212\345\244\251\347\252\227\345\217\243", nullptr));
        contactAvatarLabel->setText(QString());
        contactNameLabel->setText(QCoreApplication::translate("ChatWindow", "\350\201\224\347\263\273\344\272\272\345\220\215\347\247\260", nullptr));
        statusLabel->setText(QCoreApplication::translate("ChatWindow", "\345\234\250\347\272\277", nullptr));
        messageInputEdit->setPlaceholderText(QCoreApplication::translate("ChatWindow", "\350\276\223\345\205\245\346\266\210\346\201\257...", nullptr));
        sendButton->setText(QCoreApplication::translate("ChatWindow", "\345\217\221\351\200\201", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ChatWindow: public Ui_ChatWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHAT_WINDOW_H
