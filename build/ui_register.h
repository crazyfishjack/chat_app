/********************************************************************************
** Form generated from reading UI file 'register.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REGISTER_H
#define UI_REGISTER_H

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

class Ui_RegisterWindow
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
    QLabel *nicknameLabel;
    QLineEdit *nicknameLineEdit;
    QLabel *passwordLabel;
    QLineEdit *passwordLineEdit;
    QLabel *confirmPasswordLabel;
    QLineEdit *confirmPasswordLineEdit;
    QLabel *statusLabel;
    QSpacerItem *verticalSpacer_2;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *registerButton;
    QPushButton *cancelButton;
    QSpacerItem *horizontalSpacer_2;
    QSpacerItem *verticalSpacer_3;

    void setupUi(QWidget *RegisterWindow)
    {
        if (RegisterWindow->objectName().isEmpty())
            RegisterWindow->setObjectName(QString::fromUtf8("RegisterWindow"));
        RegisterWindow->resize(400, 400);
        RegisterWindow->setStyleSheet(QString::fromUtf8("\n"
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
        verticalLayout = new QVBoxLayout(RegisterWindow);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        titleFrame = new QFrame(RegisterWindow);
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

        verticalSpacer = new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        formLayout = new QFormLayout();
        formLayout->setObjectName(QString::fromUtf8("formLayout"));
        formLayout->setHorizontalSpacing(20);
        formLayout->setVerticalSpacing(15);
        formLayout->setContentsMargins(40, 20, 40, 20);
        usernameLabel = new QLabel(RegisterWindow);
        usernameLabel->setObjectName(QString::fromUtf8("usernameLabel"));

        formLayout->setWidget(0, QFormLayout::LabelRole, usernameLabel);

        usernameLineEdit = new QLineEdit(RegisterWindow);
        usernameLineEdit->setObjectName(QString::fromUtf8("usernameLineEdit"));

        formLayout->setWidget(0, QFormLayout::FieldRole, usernameLineEdit);

        nicknameLabel = new QLabel(RegisterWindow);
        nicknameLabel->setObjectName(QString::fromUtf8("nicknameLabel"));

        formLayout->setWidget(1, QFormLayout::LabelRole, nicknameLabel);

        nicknameLineEdit = new QLineEdit(RegisterWindow);
        nicknameLineEdit->setObjectName(QString::fromUtf8("nicknameLineEdit"));

        formLayout->setWidget(1, QFormLayout::FieldRole, nicknameLineEdit);

        passwordLabel = new QLabel(RegisterWindow);
        passwordLabel->setObjectName(QString::fromUtf8("passwordLabel"));

        formLayout->setWidget(2, QFormLayout::LabelRole, passwordLabel);

        passwordLineEdit = new QLineEdit(RegisterWindow);
        passwordLineEdit->setObjectName(QString::fromUtf8("passwordLineEdit"));
        passwordLineEdit->setEchoMode(QLineEdit::Password);

        formLayout->setWidget(2, QFormLayout::FieldRole, passwordLineEdit);

        confirmPasswordLabel = new QLabel(RegisterWindow);
        confirmPasswordLabel->setObjectName(QString::fromUtf8("confirmPasswordLabel"));

        formLayout->setWidget(3, QFormLayout::LabelRole, confirmPasswordLabel);

        confirmPasswordLineEdit = new QLineEdit(RegisterWindow);
        confirmPasswordLineEdit->setObjectName(QString::fromUtf8("confirmPasswordLineEdit"));
        confirmPasswordLineEdit->setEchoMode(QLineEdit::Password);

        formLayout->setWidget(3, QFormLayout::FieldRole, confirmPasswordLineEdit);


        verticalLayout->addLayout(formLayout);

        statusLabel = new QLabel(RegisterWindow);
        statusLabel->setObjectName(QString::fromUtf8("statusLabel"));
        statusLabel->setStyleSheet(QString::fromUtf8("color: #dc3545; font-size: 12px;"));
        statusLabel->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(statusLabel);

        verticalSpacer_2 = new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer_2);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        registerButton = new QPushButton(RegisterWindow);
        registerButton->setObjectName(QString::fromUtf8("registerButton"));

        horizontalLayout->addWidget(registerButton);

        cancelButton = new QPushButton(RegisterWindow);
        cancelButton->setObjectName(QString::fromUtf8("cancelButton"));

        horizontalLayout->addWidget(cancelButton);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(horizontalLayout);

        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer_3);


        retranslateUi(RegisterWindow);
        QObject::connect(registerButton, SIGNAL(clicked()), RegisterWindow, SLOT(onRegisterButtonClicked()));
        QObject::connect(cancelButton, SIGNAL(clicked()), RegisterWindow, SLOT(onCancelButtonClicked()));
        QObject::connect(usernameLineEdit, SIGNAL(returnPressed()), RegisterWindow, SLOT(onRegisterButtonClicked()));
        QObject::connect(nicknameLineEdit, SIGNAL(returnPressed()), RegisterWindow, SLOT(onRegisterButtonClicked()));
        QObject::connect(passwordLineEdit, SIGNAL(returnPressed()), RegisterWindow, SLOT(onRegisterButtonClicked()));
        QObject::connect(confirmPasswordLineEdit, SIGNAL(returnPressed()), RegisterWindow, SLOT(onRegisterButtonClicked()));

        QMetaObject::connectSlotsByName(RegisterWindow);
    } // setupUi

    void retranslateUi(QWidget *RegisterWindow)
    {
        RegisterWindow->setWindowTitle(QCoreApplication::translate("RegisterWindow", "\350\201\212\345\244\251\345\272\224\347\224\250 - \346\263\250\345\206\214", nullptr));
        titleLabel->setText(QCoreApplication::translate("RegisterWindow", "\350\201\212\345\244\251\345\272\224\347\224\250", nullptr));
        subtitleLabel->setText(QCoreApplication::translate("RegisterWindow", "\345\210\233\345\273\272\346\226\260\350\264\246\345\217\267", nullptr));
        usernameLabel->setText(QCoreApplication::translate("RegisterWindow", "\347\224\250\346\210\267\345\220\215:", nullptr));
        usernameLineEdit->setPlaceholderText(QCoreApplication::translate("RegisterWindow", "\350\257\267\350\276\223\345\205\245\347\224\250\346\210\267\345\220\215 (3-20\344\270\252\345\255\227\347\254\246)", nullptr));
        nicknameLabel->setText(QCoreApplication::translate("RegisterWindow", "\346\230\265\347\247\260:", nullptr));
        nicknameLineEdit->setPlaceholderText(QCoreApplication::translate("RegisterWindow", "\350\257\267\350\276\223\345\205\245\346\230\265\347\247\260 (2-30\344\270\252\345\255\227\347\254\246)", nullptr));
        passwordLabel->setText(QCoreApplication::translate("RegisterWindow", "\345\257\206\347\240\201:", nullptr));
        passwordLineEdit->setPlaceholderText(QCoreApplication::translate("RegisterWindow", "\350\257\267\350\276\223\345\205\245\345\257\206\347\240\201 (6-20\344\270\252\345\255\227\347\254\246)", nullptr));
        confirmPasswordLabel->setText(QCoreApplication::translate("RegisterWindow", "\347\241\256\350\256\244\345\257\206\347\240\201:", nullptr));
        confirmPasswordLineEdit->setPlaceholderText(QCoreApplication::translate("RegisterWindow", "\350\257\267\345\206\215\346\254\241\350\276\223\345\205\245\345\257\206\347\240\201", nullptr));
        statusLabel->setText(QString());
        registerButton->setText(QCoreApplication::translate("RegisterWindow", "\346\263\250\345\206\214", nullptr));
        cancelButton->setText(QCoreApplication::translate("RegisterWindow", "\345\217\226\346\266\210", nullptr));
    } // retranslateUi

};

namespace Ui {
    class RegisterWindow: public Ui_RegisterWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REGISTER_H
