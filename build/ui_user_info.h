/********************************************************************************
** Form generated from reading UI file 'user_info.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_USER_INFO_H
#define UI_USER_INFO_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_UserInfoWindow
{
public:
    QVBoxLayout *mainLayout;
    QHBoxLayout *contentLayout;
    QVBoxLayout *leftLayout;
    QLabel *avatarLabel;
    QPushButton *changeAvatarButton;
    QLineEdit *usernameLineEdit;
    QLineEdit *nicknameLineEdit;
    QGroupBox *passwordGroupBox;
    QVBoxLayout *passwordLayout;
    QLineEdit *oldPasswordLineEdit;
    QLineEdit *newPasswordLineEdit;
    QLineEdit *confirmPasswordLineEdit;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *buttonLayout;
    QPushButton *cancelButton;
    QSpacerItem *horizontalSpacer;
    QPushButton *saveButton;
    QLabel *statusLabel;

    void setupUi(QDialog *UserInfoWindow)
    {
        if (UserInfoWindow->objectName().isEmpty())
            UserInfoWindow->setObjectName(QString::fromUtf8("UserInfoWindow"));
        UserInfoWindow->resize(400, 450);
        UserInfoWindow->setStyleSheet(QString::fromUtf8("\n"
"QDialog#UserInfoWindow {\n"
"    background-color: #f5f7fa;\n"
"}\n"
"   "));
        mainLayout = new QVBoxLayout(UserInfoWindow);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        contentLayout = new QHBoxLayout();
        contentLayout->setObjectName(QString::fromUtf8("contentLayout"));
        leftLayout = new QVBoxLayout();
        leftLayout->setObjectName(QString::fromUtf8("leftLayout"));
        avatarLabel = new QLabel(UserInfoWindow);
        avatarLabel->setObjectName(QString::fromUtf8("avatarLabel"));
        avatarLabel->setMinimumSize(QSize(100, 100));
        avatarLabel->setMaximumSize(QSize(100, 100));
        avatarLabel->setStyleSheet(QString::fromUtf8("\n"
"QLabel#avatarLabel {\n"
"    background-color: #e0e0e0;\n"
"    border-radius: 50px;\n"
"    border: 2px solid #007acc;\n"
"}\n"
"          "));
        avatarLabel->setAlignment(Qt::AlignCenter);

        leftLayout->addWidget(avatarLabel);

        changeAvatarButton = new QPushButton(UserInfoWindow);
        changeAvatarButton->setObjectName(QString::fromUtf8("changeAvatarButton"));
        changeAvatarButton->setStyleSheet(QString::fromUtf8("\n"
"QPushButton#changeAvatarButton {\n"
"    background-color: #f5f5f5;\n"
"    border: 1px solid #ddd;\n"
"    border-radius: 4px;\n"
"    padding: 5px;\n"
"    font-size: 12px;\n"
"    margin-top: 5px;\n"
"}\n"
"\n"
"QPushButton#changeAvatarButton:hover {\n"
"    background-color: #e0e0e0;\n"
"}\n"
"          "));

        leftLayout->addWidget(changeAvatarButton);

        usernameLineEdit = new QLineEdit(UserInfoWindow);
        usernameLineEdit->setObjectName(QString::fromUtf8("usernameLineEdit"));
        usernameLineEdit->setStyleSheet(QString::fromUtf8("\n"
"QLineEdit {\n"
"    border: 1px solid #ddd;\n"
"    border-radius: 4px;\n"
"    padding: 8px;\n"
"    margin-top: 10px;\n"
"}\n"
"          "));

        leftLayout->addWidget(usernameLineEdit);

        nicknameLineEdit = new QLineEdit(UserInfoWindow);
        nicknameLineEdit->setObjectName(QString::fromUtf8("nicknameLineEdit"));
        nicknameLineEdit->setStyleSheet(QString::fromUtf8("\n"
"QLineEdit {\n"
"    border: 1px solid #ddd;\n"
"    border-radius: 4px;\n"
"    padding: 8px;\n"
"    margin-top: 10px;\n"
"}\n"
"          "));

        leftLayout->addWidget(nicknameLineEdit);


        contentLayout->addLayout(leftLayout);

        passwordGroupBox = new QGroupBox(UserInfoWindow);
        passwordGroupBox->setObjectName(QString::fromUtf8("passwordGroupBox"));
        passwordGroupBox->setStyleSheet(QString::fromUtf8("\n"
"QGroupBox#passwordGroupBox {\n"
"    border: 1px solid #ddd;\n"
"    border-radius: 4px;\n"
"    padding: 10px;\n"
"    margin-left: 15px;\n"
"}\n"
"\n"
"QGroupBox#passwordGroupBox::title {\n"
"    subcontrol-origin: margin;\n"
"    left: 10px;\n"
"    padding: 0 3px 0 3px;\n"
"    font-size: 12px;\n"
"    color: #666;\n"
"}\n"
"        "));
        passwordLayout = new QVBoxLayout(passwordGroupBox);
        passwordLayout->setObjectName(QString::fromUtf8("passwordLayout"));
        oldPasswordLineEdit = new QLineEdit(passwordGroupBox);
        oldPasswordLineEdit->setObjectName(QString::fromUtf8("oldPasswordLineEdit"));
        oldPasswordLineEdit->setEchoMode(QLineEdit::Password);
        oldPasswordLineEdit->setStyleSheet(QString::fromUtf8("\n"
"QLineEdit {\n"
"    border: 1px solid #ddd;\n"
"    border-radius: 4px;\n"
"    padding: 8px;\n"
"    margin-top: 5px;\n"
"}\n"
"           "));

        passwordLayout->addWidget(oldPasswordLineEdit);

        newPasswordLineEdit = new QLineEdit(passwordGroupBox);
        newPasswordLineEdit->setObjectName(QString::fromUtf8("newPasswordLineEdit"));
        newPasswordLineEdit->setEchoMode(QLineEdit::Password);
        newPasswordLineEdit->setStyleSheet(QString::fromUtf8("\n"
"QLineEdit {\n"
"    border: 1px solid #ddd;\n"
"    border-radius: 4px;\n"
"    padding: 8px;\n"
"    margin-top: 10px;\n"
"}\n"
"           "));

        passwordLayout->addWidget(newPasswordLineEdit);

        confirmPasswordLineEdit = new QLineEdit(passwordGroupBox);
        confirmPasswordLineEdit->setObjectName(QString::fromUtf8("confirmPasswordLineEdit"));
        confirmPasswordLineEdit->setEchoMode(QLineEdit::Password);
        confirmPasswordLineEdit->setStyleSheet(QString::fromUtf8("\n"
"QLineEdit {\n"
"    border: 1px solid #ddd;\n"
"    border-radius: 4px;\n"
"    padding: 8px;\n"
"    margin-top: 10px;\n"
"}\n"
"           "));

        passwordLayout->addWidget(confirmPasswordLineEdit);


        contentLayout->addWidget(passwordGroupBox);


        mainLayout->addLayout(contentLayout);

        verticalSpacer = new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding);

        mainLayout->addItem(verticalSpacer);

        buttonLayout = new QHBoxLayout();
        buttonLayout->setObjectName(QString::fromUtf8("buttonLayout"));
        cancelButton = new QPushButton(UserInfoWindow);
        cancelButton->setObjectName(QString::fromUtf8("cancelButton"));
        cancelButton->setStyleSheet(QString::fromUtf8("\n"
"QPushButton#cancelButton {\n"
"    background-color: #f5f5f5;\n"
"    border: 1px solid #ddd;\n"
"    border-radius: 4px;\n"
"    padding: 10px 20px;\n"
"    font-size: 14px;\n"
"    min-width: 100px;\n"
"}\n"
"\n"
"QPushButton#cancelButton:hover {\n"
"    background-color: #e0e0e0;\n"
"}\n"
"        "));

        buttonLayout->addWidget(cancelButton);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        buttonLayout->addItem(horizontalSpacer);

        saveButton = new QPushButton(UserInfoWindow);
        saveButton->setObjectName(QString::fromUtf8("saveButton"));
        saveButton->setStyleSheet(QString::fromUtf8("\n"
"QPushButton#saveButton {\n"
"    background-color: #007acc;\n"
"    color: white;\n"
"    border: none;\n"
"    border-radius: 4px;\n"
"    padding: 10px 20px;\n"
"    font-size: 14px;\n"
"    min-width: 100px;\n"
"}\n"
"\n"
"QPushButton#saveButton:hover {\n"
"    background-color: #0099ff;\n"
"}\n"
"        "));

        buttonLayout->addWidget(saveButton);


        mainLayout->addLayout(buttonLayout);

        statusLabel = new QLabel(UserInfoWindow);
        statusLabel->setObjectName(QString::fromUtf8("statusLabel"));
        statusLabel->setAlignment(Qt::AlignCenter);
        statusLabel->setStyleSheet(QString::fromUtf8("\n"
"QLabel#statusLabel {\n"
"    font-size: 12px;\n"
"    margin-top: 10px;\n"
"    margin-bottom: 10px;\n"
"}\n"
"      "));

        mainLayout->addWidget(statusLabel);


        retranslateUi(UserInfoWindow);
        QObject::connect(cancelButton, SIGNAL(clicked()), UserInfoWindow, SLOT(close()));

        saveButton->setDefault(true);


        QMetaObject::connectSlotsByName(UserInfoWindow);
    } // setupUi

    void retranslateUi(QDialog *UserInfoWindow)
    {
        UserInfoWindow->setWindowTitle(QCoreApplication::translate("UserInfoWindow", "\347\224\250\346\210\267\344\277\241\346\201\257", nullptr));
        avatarLabel->setText(QString());
        changeAvatarButton->setText(QCoreApplication::translate("UserInfoWindow", "\347\202\271\345\207\273\344\277\256\346\224\271\345\244\264\345\203\217", nullptr));
        usernameLineEdit->setPlaceholderText(QCoreApplication::translate("UserInfoWindow", "\347\224\250\346\210\267\345\220\215", nullptr));
        nicknameLineEdit->setPlaceholderText(QCoreApplication::translate("UserInfoWindow", "\346\230\265\347\247\260", nullptr));
        passwordGroupBox->setTitle(QCoreApplication::translate("UserInfoWindow", "\344\277\256\346\224\271\345\257\206\347\240\201", nullptr));
        oldPasswordLineEdit->setPlaceholderText(QCoreApplication::translate("UserInfoWindow", "\346\227\247\345\257\206\347\240\201", nullptr));
        newPasswordLineEdit->setPlaceholderText(QCoreApplication::translate("UserInfoWindow", "\346\226\260\345\257\206\347\240\201", nullptr));
        confirmPasswordLineEdit->setPlaceholderText(QCoreApplication::translate("UserInfoWindow", "\347\241\256\350\256\244\346\226\260\345\257\206\347\240\201", nullptr));
        cancelButton->setText(QCoreApplication::translate("UserInfoWindow", "\345\217\226\346\266\210", nullptr));
        saveButton->setText(QCoreApplication::translate("UserInfoWindow", "\344\277\235\345\255\230", nullptr));
        statusLabel->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class UserInfoWindow: public Ui_UserInfoWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_USER_INFO_H
