#ifndef THREAD_POOL_MANAGER_H
#define THREAD_POOL_MANAGER_H

#include <QObject>
#include <QThreadPool>
#include <QThread>
#include <QHash>
#include <QPointer>
#include <functional>
#include <QTimer>

// 任务优先级枚举
enum class TaskPriority {
    HIGH = 0,
    MEDIUM = 1,
    LOW = 2
};

/**
 * @brief ThreadPoolManager类
 * 
 * 该类用于管理应用程序中的线程池，将Redis管理、聊天等任务提交到线程池处理
 * 实现主线程负责UI渲染，线程池负责后台任务的架构
 */
class ThreadPoolManager : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 获取单例实例
     * @return 单例实例引用
     */
    static ThreadPoolManager& getInstance();
    
    /**
     * @brief 禁止拷贝构造
     */
    ThreadPoolManager(const ThreadPoolManager&) = delete;
    
    /**
     * @brief 禁止赋值操作
     */
    ThreadPoolManager& operator=(const ThreadPoolManager&) = delete;
    
    /**
     * @brief 获取线程池实例
     * @return 线程池指针
     */
    QThreadPool* getThreadPool();
    
    /**
     * @brief 提交任务到线程池
     * @param task 任务函数
     * @param priority 任务优先级
     */
    void submitTask(std::function<void()> task, TaskPriority priority = TaskPriority::MEDIUM);
    
    /**
     * @brief 提交Redis相关任务
     * @param task Redis任务函数
     */
    void submitRedisTask(std::function<void()> task);
    
    /**
     * @brief 提交聊天相关任务
     * @param username 联系人用户名
     * @param task 聊天任务函数
     */
    void submitChatTask(const QString& username, std::function<void()> task);
    
    /**
     * @brief 停止并清理所有资源
     */
    void shutdown();
    
    /**
     * @brief 获取活跃线程数
     * @return 活跃线程数
     */
    int activeThreadCount() const;
    
    /**
     * @brief 获取线程池最大线程数
     * @return 最大线程数
     */
    int maxThreadCount() const;
    
    /**
     * @brief 启用或禁用调试日志
     * @param enable 是否启用调试日志
     */
    void setDebugEnabled(bool enable);
    
    /**
     * @brief 检查调试日志是否启用
     * @return 是否启用调试日志
     */
    bool isDebugEnabled() const;

signals:
    /**
     * @brief 线程池停止信号
     */
    void stopped();
    
    /**
     * @brief 任务执行完成信号
     */
    void taskCompleted();
    
    /**
     * @brief 线程池状态变化信号
     * @param activeThreads 活跃线程数
     * @param maxThreads 最大线程数
     */
    void threadPoolStatusChanged(int activeThreads, int maxThreads);

private slots:
    /**
     * @brief 定期检查并输出线程池状态
     */
    void onStatusCheckTimerTimeout();

private:
    /**
     * @brief 私有构造函数
     */
    explicit ThreadPoolManager(QObject *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~ThreadPoolManager() override;
    
    // 单例实例指针
    static ThreadPoolManager* m_instance;
    
    // 线程池实例
    QThreadPool* m_threadPool;
    
    // 线程池运行状态
    bool m_isRunning;
    
    // 任务序列号，用于相同优先级任务的执行顺序
    int m_taskSequence;
    
    // 调试日志开关
    bool m_debugEnabled;
    
    // 状态检查定时器
    QTimer* m_statusCheckTimer;
    
    // 线程池最大线程数
    static const int MAX_THREADS = 8; // 支持更多并发任务
};

#endif // THREAD_POOL_MANAGER_H