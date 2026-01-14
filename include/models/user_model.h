#ifndef USER_MODEL_H
#define USER_MODEL_H

#include <QString>
#include <QDateTime>
#include <QMetaType>

// 用户信息结构体
enum class LoginResult {
    SUCCESS,
    INVALID_CREDENTIALS,
    USER_NOT_FOUND,
    PASSWORD_INCORRECT,
    NETWORK_ERROR,
    SERVER_ERROR,
    UNKNOWN_ERROR
};

struct UserInfo {
    QString username;
    QString nickname;
    QString avatar;
    int userId;
    QString token;
};

Q_DECLARE_METATYPE(UserInfo);

enum class RegisterResult {
    SUCCESS,
    USERNAME_EXISTS,
    INVALID_USERNAME,
    INVALID_PASSWORD,
    INVALID_NICKNAME,
    NETWORK_ERROR,
    SERVER_ERROR,
    UNKNOWN_ERROR
};

#endif // USER_MODEL_H