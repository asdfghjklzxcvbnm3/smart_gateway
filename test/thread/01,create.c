#include <stdio.h>
#include <pthread.h>
#include "../../thirdparty/log/log.h"
static void *thread1_func(void *arg)
{
    log_debug("线程1执行");
    return NULL;
}
static void *thread2_func(void *arg)
{
    log_debug("线程2执行");
    return NULL;
}
int main(int argc, char const *argv[])
{
   
    log_debug("主线程执行");
    pthread_t thread1, thread2;
    pthread_create(&thread1, NULL, thread1_func, NULL);
    pthread_create(&thread2, NULL, thread2_func, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    return 0;
}
