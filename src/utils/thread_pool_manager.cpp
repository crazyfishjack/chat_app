#include "utils/thread_pool_manager.h"
#include <QDebug>
#include <QRunnable>

// 初始化静态成员变量
ThreadPoolManager* ThreadPoolManager::m_instance = nullptr;

// 自定义任务类，支持优先级
class PriorityRunnable : public QRunnable {
public:
    explicit PriorityRunnable(std::function<void()> task, TaskPriority priority, bool debugEnabled)
        : m_task(std::move(task)), m_priority(priority), m_debugEnabled(debugEnabled) {
        // 设置线程优先级
        QThread::Priority threadPriority = QThread::NormalPriority;
        if (priority == TaskPriority::HIGH) {
            threadPriority = QThread::HighPriority;
        } else if (priority == TaskPriority::LOW) {
            threadPriority = QThread::LowPriority;
        }
        // 注意：QRunnable::setPriority() 已过时并被移除，不再设置
    }
    
    void run() override {
        // 设置当前线程优先级
        QThread::currentThread()->setPriority(static_cast<QThread::Priority>(priority()));
        
        if (m_debugEnabled) {
            qDebug() << "PriorityRunnable: Task started with priority" << static_cast<int>(priority()) 
                     << "Thread ID:" << QThread::currentThreadId();
        }
        
        try {
            m_task();
            
            if (m_debugEnabled) {
                qDebug() << "PriorityRunnable: Task completed with priority" << static_cast<int>(priority()) 
                         << "Thread ID:" << QThread::currentThreadId();
            }
        } catch (const std::exception& e) {
            qDebug() << "Exception in task:" << e.what();
        }
    }
    
    TaskPriority priority() const { return m_priority; }
    
private:
    std::function<void()> m_task;
    TaskPriority m_priority;
    bool m_debugEnabled;
};

ThreadPoolManager::ThreadPoolManager(QObject *parent)
    : QObject(parent),
      m_isRunning(true),
      m_taskSequence(0),
      m_debugEnabled(true) // 默认启用调试日志
{
    qDebug() << "ThreadPoolManager::ThreadPoolManager() called, thread ID:" << QThread::currentThreadId();
    
    // 创建线程池实例
    m_threadPool = QThreadPool::globalInstance();
    m_threadPool->setMaxThreadCount(MAX_THREADS);
    m_threadPool->setExpiryTimeout(30000); // 30秒超时
    qDebug() << "ThreadPoolManager: Thread pool max thread count set to" << MAX_THREADS;
    
    // 创建状态检查定时器
    m_statusCheckTimer = new QTimer(this);
    m_statusCheckTimer->setInterval(10000); // 每10秒检查一次
    connect(m_statusCheckTimer, &QTimer::timeout, this, &ThreadPoolManager::onStatusCheckTimerTimeout);
    m_statusCheckTimer->start();
    
    // 初始状态检查
    onStatusCheckTimerTimeout();
}

ThreadPoolManager::~ThreadPoolManager()
{
    qDebug() << "ThreadPoolManager::~ThreadPoolManager() called, thread ID:" << QThread::currentThreadId();
    shutdown();
}

ThreadPoolManager& ThreadPoolManager::getInstance()
{
    if (!m_instance) {
        m_instance = new ThreadPoolManager();
    }
    return *m_instance;
}

QThreadPool* ThreadPoolManager::getThreadPool()
{
    return m_threadPool;
}

void ThreadPoolManager::submitTask(std::function<void()> task, TaskPriority priority)
{
    if (!task || !m_isRunning) {
        if (m_debugEnabled) {
            qDebug() << "ThreadPoolManager: Invalid task or thread pool is not running";
        }
        return;
    }
    
    // 创建自定义Runnable任务
    PriorityRunnable* runnable = new PriorityRunnable(std::move(task), priority, m_debugEnabled);
    // 设置自动删除
    runnable->setAutoDelete(true);
    
    // 根据优先级调整任务提交方式
    if (priority == TaskPriority::HIGH) {
        // 高优先级任务，立即执行
        m_threadPool->start(runnable);
    } else {
        // 中低优先级任务，正常排队
        m_threadPool->start(runnable);
    }
    
    if (m_debugEnabled) {
        qDebug() << "ThreadPoolManager: Task submitted with priority" << static_cast<int>(priority) 
                 << "Active threads:" << m_threadPool->activeThreadCount()
                 << "Max threads:" << m_threadPool->maxThreadCount();
    }
}

void ThreadPoolManager::submitRedisTask(std::function<void()> task)
{
    // Redis任务使用高优先级
    submitTask(std::move(task), TaskPriority::HIGH);
}

void ThreadPoolManager::submitChatTask(const QString& username, std::function<void()> task)
{
    Q_UNUSED(username);
    // 聊天任务使用中优先级
    submitTask(std::move(task), TaskPriority::MEDIUM);
}

void ThreadPoolManager::shutdown()
{
    if (m_debugEnabled) {
        qDebug() << "ThreadPoolManager::shutdown() called, thread ID:" << QThread::currentThreadId();
    }
    
    m_isRunning = false;
    
    // 停止状态检查定时器
    if (m_statusCheckTimer) {
        m_statusCheckTimer->stop();
        delete m_statusCheckTimer;
        m_statusCheckTimer = nullptr;
    }
    
    // 等待所有任务完成
    m_threadPool->waitForDone();
    
    emit stopped();
    if (m_debugEnabled) {
        qDebug() << "ThreadPoolManager: Thread pool shutdown completed";
    }
}

int ThreadPoolManager::activeThreadCount() const
{
    return m_threadPool->activeThreadCount();
}

int ThreadPoolManager::maxThreadCount() const
{
    return m_threadPool->maxThreadCount();
}

void ThreadPoolManager::setDebugEnabled(bool enable)
{
    m_debugEnabled = enable;
    qDebug() << "ThreadPoolManager: Debug logging" << (enable ? "enabled" : "disabled");
}

bool ThreadPoolManager::isDebugEnabled() const
{
    return m_debugEnabled;
}

void ThreadPoolManager::onStatusCheckTimerTimeout()
{
    if (!m_isRunning) {
        return;
    }
    
    int activeThreads = m_threadPool->activeThreadCount();
    int maxThreads = m_threadPool->maxThreadCount();
    
    // 输出线程池状态
    if (m_debugEnabled) {
        qDebug() << "ThreadPoolManager: Status - Active threads:" << activeThreads
                 << "Max threads:" << maxThreads
                 << "Expiry timeout:" << m_threadPool->expiryTimeout();
    }
    
    // 发送线程池状态变化信号
    emit threadPoolStatusChanged(activeThreads, maxThreads);
}