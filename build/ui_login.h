/********************************************************************************
** Form generated from reading UI file 'login.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGIN_H
#define UI_LOGIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LoginWindow
{
public:
    QVBoxLayout *verticalLayout;
    QFrame *titleFrame;
    QVBoxLayout *verticalLayout_2;
    QLabel *titleLabel;
    QLabel *subtitleLabel;
    QSpacerItem *verticalSpacer;
    QFormLayout *formLayout;
    QLabel *usernameLabel;
    QLineEdit *usernameLineEdit;
    QLabel *passwordLabel;
    QLineEdit *passwordLineEdit;
    QSpacerItem *verticalSpacer_2;
    QLabel *statusLabel;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *loginButton;
    QPushButton *cancelButton;
    QSpacerItem *horizontalSpacer_2;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_3;
    QLabel *registerLabel;
    QPushButton *registerButton;
    QSpacerItem *horizontalSpacer_4;
    QSpacerItem *verticalSpacer_3;

    void setupUi(QWidget *LoginWindow)
    {
        if (LoginWindow->objectName().isEmpty())
            LoginWindow->setObjectName(QString::fromUtf8("LoginWindow"));
        LoginWindow->resize(400, 300);
        LoginWindow->setStyleSheet(QString::fromUtf8("\n"
"QWidget {\n"
"    background-color: #f0f0f0;\n"
"    font-family: Arial, sans-serif;\n"
"}\n"
"\n"
"QLabel {\n"
"    font-size: 14px;\n"
"    color: #333;\n"
"}\n"
"\n"
"QLineEdit {\n"
"    background-color: white;\n"
"    border: 1px solid #ddd;\n"
"    border-radius: 4px;\n"
"    padding: 8px;\n"
"    font-size: 14px;\n"
"    selection-background-color: #007acc;\n"
"}\n"
"\n"
"QLineEdit:focus {\n"
"    border-color: #007acc;\n"
"    outline: none;\n"
"}\n"
"\n"
"QPushButton {\n"
"    background-color: #007acc;\n"
"    color: white;\n"
"    border: none;\n"
"    border-radius: 4px;\n"
"    padding: 10px 20px;\n"
"    font-size: 14px;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #005fa3;\n"
"}\n"
"\n"
"QPushButton:pressed {\n"
"    background-color: #004080;\n"
"}\n"
"\n"
"QPushButton#cancelButton {\n"
"    background-color: #6c757d;\n"
"}\n"
"\n"
"QPushButton#cancelButton:hover {\n"
"    background-color: #5a6268;\n"
"}\n"
"\n"
"QPushButton#cancelButton:pressed "
                        "{\n"
"    background-color: #495057;\n"
"}\n"
"\n"
"QFrame#titleFrame {\n"
"    background-color: #007acc;\n"
"    color: white;\n"
"}\n"
"   "));
        verticalLayout = new QVBoxLayout(LoginWindow);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        titleFrame = new QFrame(LoginWindow);
        titleFrame->setObjectName(QString::fromUtf8("titleFrame"));
        titleFrame->setMinimumSize(QSize(0, 60));
        titleFrame->setStyleSheet(QString::fromUtf8("background-color: #007acc;"));
        verticalLayout_2 = new QVBoxLayout(titleFrame);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        titleLabel = new QLabel(titleFrame);
        titleLabel->setObjectName(QString::fromUtf8("titleLabel"));
        titleLabel->setStyleSheet(QString::fromUtf8("color: white; font-size: 20px; font-weight: bold;"));
        titleLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(titleLabel, 0, Qt::AlignHCenter);

        subtitleLabel = new QLabel(titleFrame);
        subtitleLabel->setObjectName(QString::fromUtf8("subtitleLabel"));
        subtitleLabel->setStyleSheet(QString::fromUtf8("color: white; font-size: 12px;"));
        subtitleLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(subtitleLabel, 0, Qt::AlignHCenter);


        verticalLayout->addWidget(titleFrame);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        formLayout = new QFormLayout();
        formLayout->setObjectName(QString::fromUtf8("formLayout"));
        formLayout->setHorizontalSpacing(20);
        formLayout->setVerticalSpacing(15);
        formLayout->setContentsMargins(40, 20, 40, 20);
        usernameLabel = new QLabel(LoginWindow);
        usernameLabel->setObjectName(QString::fromUtf8("usernameLabel"));

        formLayout->setWidget(0, QFormLayout::LabelRole, usernameLabel);

        usernameLineEdit = new QLineEdit(LoginWindow);
        usernameLineEdit->setObjectName(QString::fromUtf8("usernameLineEdit"));

        formLayout->setWidget(0, QFormLayout::FieldRole, usernameLineEdit);

        passwordLabel = new QLabel(LoginWindow);
        passwordLabel->setObjectName(QString::fromUtf8("passwordLabel"));

        formLayout->setWidget(1, QFormLayout::LabelRole, passwordLabel);

        passwordLineEdit = new QLineEdit(LoginWindow);
        passwordLineEdit->setObjectName(QString::fromUtf8("passwordLineEdit"));
        passwordLineEdit->setEchoMode(QLineEdit::Password);

        formLayout->setWidget(1, QFormLayout::FieldRole, passwordLineEdit);


        verticalLayout->addLayout(formLayout);

        verticalSpacer_2 = new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer_2);

        statusLabel = new QLabel(LoginWindow);
        statusLabel->setObjectName(QString::fromUtf8("statusLabel"));
        statusLabel->setStyleSheet(QString::fromUtf8("color: #dc3545; font-size: 12px;"));
        statusLabel->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(statusLabel);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        loginButton = new QPushButton(LoginWindow);
        loginButton->setObjectName(QString::fromUtf8("loginButton"));

        horizontalLayout->addWidget(loginButton);

        cancelButton = new QPushButton(LoginWindow);
        cancelButton->setObjectName(QString::fromUtf8("cancelButton"));

        horizontalLayout->addWidget(cancelButton);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_3);

        registerLabel = new QLabel(LoginWindow);
        registerLabel->setObjectName(QString::fromUtf8("registerLabel"));

        horizontalLayout_2->addWidget(registerLabel, 0, Qt::AlignHCenter);

        registerButton = new QPushButton(LoginWindow);
        registerButton->setObjectName(QString::fromUtf8("registerButton"));
        registerButton->setStyleSheet(QString::fromUtf8("background-color: transparent; color: #007acc; border: none; padding: 0; font-weight: normal;"));

        horizontalLayout_2->addWidget(registerButton, 0, Qt::AlignHCenter);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_4);


        verticalLayout->addLayout(horizontalLayout_2);

        verticalSpacer_3 = new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer_3);


        retranslateUi(LoginWindow);
        QObject::connect(loginButton, SIGNAL(clicked()), LoginWindow, SLOT(onLoginButtonClicked()));
        QObject::connect(cancelButton, SIGNAL(clicked()), LoginWindow, SLOT(onCancelButtonClicked()));
        QObject::connect(usernameLineEdit, SIGNAL(returnPressed()), LoginWindow, SLOT(onLoginButtonClicked()));
        QObject::connect(passwordLineEdit, SIGNAL(returnPressed()), LoginWindow, SLOT(onLoginButtonClicked()));
        QObject::connect(registerButton, SIGNAL(clicked()), LoginWindow, SLOT(onRegisterButtonClicked()));

        QMetaObject::connectSlotsByName(LoginWindow);
    } // setupUi

    void retranslateUi(QWidget *LoginWindow)
    {
        LoginWindow->setWindowTitle(QCoreApplication::translate("LoginWindow", "\350\201\212\345\244\251\345\272\224\347\224\250 - \347\231\273\345\275\225", nullptr));
        titleLabel->setText(QCoreApplication::translate("LoginWindow", "\350\201\212\345\244\251\345\272\224\347\224\250", nullptr));
        subtitleLabel->setText(QCoreApplication::translate("LoginWindow", "\350\257\267\347\231\273\345\275\225\344\273\245\347\273\247\347\273\255", nullptr));
        usernameLabel->setText(QCoreApplication::translate("LoginWindow", "\347\224\250\346\210\267\345\220\215:", nullptr));
        usernameLineEdit->setPlaceholderText(QCoreApplication::translate("LoginWindow", "\350\257\267\350\276\223\345\205\245\347\224\250\346\210\267\345\220\215", nullptr));
        passwordLabel->setText(QCoreApplication::translate("LoginWindow", "\345\257\206\347\240\201:", nullptr));
        passwordLineEdit->setPlaceholderText(QCoreApplication::translate("LoginWindow", "\350\257\267\350\276\223\345\205\245\345\257\206\347\240\201", nullptr));
        statusLabel->setText(QString());
        loginButton->setText(QCoreApplication::translate("LoginWindow", "\347\231\273\345\275\225", nullptr));
        cancelButton->setText(QCoreApplication::translate("LoginWindow", "\345\217\226\346\266\210", nullptr));
        registerLabel->setText(QCoreApplication::translate("LoginWindow", "\350\277\230\346\262\241\346\234\211\350\264\246\345\217\267\357\274\237", nullptr));
        registerButton->setText(QCoreApplication::translate("LoginWindow", "\347\253\213\345\215\263\346\263\250\345\206\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LoginWindow: public Ui_LoginWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGIN_H
