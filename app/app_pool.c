#include "app_pool.h"
static mqd_t mq;
static pthread_t *threads;
static  int pool_size;

// 逻辑是
// 现初始化线程池，
// 然后将任务 注册进消息队列中
// 然后 我初始化线程池 创建的多个一样线程 去监听消息队列中是否有任务
// 如果有任务 就去执行任务
static void *thread_func(void *arg)
{
    // 时刻监听消息队列是否有任务
    Task task;
    while (1)
    {
        mq_receive(mq, (char *)&task, sizeof(Task), NULL);
        task.func(task.arg);
    }
}
/**
 * @brief初始化线程池(同时创建消息队列)
 * @param size线程池大小
 * @return int 0:成功 -1:失败
 */
int app_pool_init(int size)
{
    // 创建消息队列
    struct mq_attr attr;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = sizeof(Task);

    mq = mq_open("test", O_CREAT | O_RDWR, 0666, &attr);
    if (mq == -1)
    {
        // log_fatal("创建消息队列失败");
        return -1;
    }
    // 创建线程池
    // 开辟线程池的空间（数组容器）
    pool_size = size;
    threads = (pthread_t *)malloc(sizeof(pthread_t) * size);
    // 通过循环创建多个线程
    for (int i = 0; i < size; i++)
    {
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    return 0;
}

/**
 * @brief关闭线程池
 * @return int 0:成功 -1:失败
 */
int app_pool_close()
{
    // 主动停止进程
    for (int i = 0; i < pool_size; i++)
    {
        pthread_cancel(threads[i]);
        pthread_join(threads[i], NULL);
    }
    free(threads);
    mq_close(mq);

    return 0;
}

/**
 * @brief向线程池中添加任务
 * @paramfunc任务函数
 * @paramargv任务参数
 */
int app_pool_registerTask(int (*func)(void *), void *argv)
{
    // 注册任务
    Task task = {
        .func = func,
        .arg = argv};

    // 将任务发送到消息队列中

    return mq_send(mq, (const char *)&task, sizeof(Task), 0);
    ;
}