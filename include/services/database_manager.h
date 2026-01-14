#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <QDebug>
#include <memory>

/**
 * @brief 数据库管理器类
 * 
 * 负责管理与MySQL数据库的连接，提供数据库操作的基本接口
 * 采用单例模式，确保全局只有一个数据库连接实例
 */
class DatabaseManager {
public:
    /**
     * @brief 获取数据库管理器单例实例
     * @return DatabaseManager& 数据库管理器引用
     */
    static DatabaseManager& getInstance();
    
    /**
     * @brief 初始化数据库连接
     * @param host 数据库主机地址
     * @param port 数据库端口
     * @param database 数据库名称
     * @param username 数据库用户名
     * @param password 数据库密码
     * @return bool 初始化成功返回true，否则返回false
     */
    bool initialize(const QString& host, int port, const QString& database, 
                   const QString& username, const QString& password);
    
    /**
     * @brief 检查数据库连接状态
     * @return bool 连接正常返回true，否则返回false
     */
    bool isConnected() const;
    
    /**
     * @brief 获取数据库连接对象
     * @return QSqlDatabase& 数据库连接对象引用
     */
    QSqlDatabase& getDatabase();
    
    /**
     * @brief 执行SQL查询
     * @param query SQL查询语句
     * @return QSqlQuery 执行结果
     */
    QSqlQuery executeQuery(const QString& query);
    
    /**
     * @brief 执行SQL语句（无返回结果）
     * @param query SQL语句
     * @return bool 执行成功返回true，否则返回false
     */
    bool execute(const QString& query);

private:
    /**
     * @brief 私有构造函数（单例模式）
     */
    DatabaseManager();
    
    /**
     * @brief 析构函数
     */
    ~DatabaseManager();
    
    /**
     * @brief 禁用拷贝构造函数
     */
    DatabaseManager(const DatabaseManager&) = delete;
    
    /**
     * @brief 禁用赋值操作符
     */
    DatabaseManager& operator=(const DatabaseManager&) = delete;
    
    QSqlDatabase m_db;       // 数据库连接对象
    bool m_isConnected;      // 连接状态标记
};

#endif // DATABASE_MANAGER_H
