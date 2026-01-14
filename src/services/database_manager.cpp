#include "services/database_manager.h"
#include <QCoreApplication>

/**
 * @brief DatabaseManager构造函数
 * 
 * 初始化数据库连接对象
 */
DatabaseManager::DatabaseManager() : m_isConnected(false) {
    // 注册MySQL驱动
    QCoreApplication::addLibraryPath("./sqldrivers");
}

/**
 * @brief DatabaseManager析构函数
 * 
 * 关闭数据库连接
 */
DatabaseManager::~DatabaseManager() {
    if (m_isConnected) {
        m_db.close();
        qDebug() << "Database connection closed.";
    }
}

/**
 * @brief 获取数据库管理器单例实例
 * @return DatabaseManager& 数据库管理器引用
 */
DatabaseManager& DatabaseManager::getInstance() {
    static DatabaseManager instance;
    return instance;
}

/**
 * @brief 初始化数据库连接
 * @param host 数据库主机地址
 * @param port 数据库端口
 * @param database 数据库名称
 * @param username 数据库用户名
 * @param password 数据库密码
 * @return bool 初始化成功返回true，否则返回false
 */
bool DatabaseManager::initialize(const QString& host, int port, const QString& database, 
                                 const QString& username, const QString& password) {
    // 检查是否已连接
    if (m_isConnected) {
        qDebug() << "Database already connected.";
        return true;
    }
    
    // 检查MySQL驱动是否可用
    if (!QSqlDatabase::isDriverAvailable("QMYSQL")) {
        qDebug() << "MySQL driver not available!";
        return false;
    }
    
    // 创建数据库连接
    m_db = QSqlDatabase::addDatabase("QMYSQL");
    m_db.setHostName(host);
    m_db.setPort(port);
    m_db.setDatabaseName(database);
    m_db.setUserName(username);
    m_db.setPassword(password);
    
    // 打开数据库连接
    if (!m_db.open()) {
        qDebug() << "Failed to connect to database:" << m_db.lastError().text();
        return false;
    }
    
    m_isConnected = true;
    qDebug() << "Database connected successfully!";
    return true;
}

/**
 * @brief 检查数据库连接状态
 * @return bool 连接正常返回true，否则返回false
 */
bool DatabaseManager::isConnected() const {
    return m_isConnected && m_db.isOpen();
}

/**
 * @brief 获取数据库连接对象
 * @return QSqlDatabase& 数据库连接对象引用
 */
QSqlDatabase& DatabaseManager::getDatabase() {
    return m_db;
}

/**
 * @brief 执行SQL查询
 * @param query SQL查询语句
 * @return QSqlQuery 执行结果
 */
QSqlQuery DatabaseManager::executeQuery(const QString& query) {
    if (!isConnected()) {
        qDebug() << "Database not connected!";
        return QSqlQuery();
    }
    
    QSqlQuery sqlQuery(m_db);
    if (!sqlQuery.exec(query)) {
        qDebug() << "Query failed:" << sqlQuery.lastError().text();
        qDebug() << "Query:" << query;
    }
    
    return sqlQuery;
}

/**
 * @brief 执行SQL语句（无返回结果）
 * @param query SQL语句
 * @return bool 执行成功返回true，否则返回false
 */
bool DatabaseManager::execute(const QString& query) {
    if (!isConnected()) {
        qDebug() << "Database not connected!";
        return false;
    }
    
    QSqlQuery sqlQuery(m_db);
    if (!sqlQuery.exec(query)) {
        qDebug() << "Execution failed:" << sqlQuery.lastError().text();
        qDebug() << "Query:" << query;
        return false;
    }
    
    return true;
}
