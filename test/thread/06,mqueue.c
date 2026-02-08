#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <mqueue.h>
#include <unistd.h>
#include <pthread.h>
// 实现线程之间的通讯
mqd_t mq;
void *send_msg(void *arg)
{
    printf("send msg\n");
    char buf[256] = "hello world";
    int mf = mq_send(mq, buf, strlen(buf), 2);
    if (mf == -1)
    {
        perror("mq_send");
        exit(1);
    }
}
void *recv_msg(void *arg)
{
    sleep(1);
    printf("recv msg\n");
    char buf[256];
    int mf = mq_receive(mq, buf, 256, NULL);
    if (mf == -1)
    {
        perror("mq_receive");
        exit(1);
    }
    printf("receive msg: %s\n", buf);
}
int main(int argc, char const *argv[])
{
    // 创建队列
    struct mq_attr attr;
    attr.mq_maxmsg = 10;   // 消息数量
    attr.mq_msgsize = 256; // 每个消息的字节数
    // 如果没有创建 就创建 | 读写标志 O_CREAT | O_RDWR  权限 0666
    mq = mq_open("/mq_test", O_CREAT | O_RDWR, 0666, &attr);
    if (mq == -1)
    {
        perror("mq_open");
        exit(1);                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
    }
    // 创建发送消息线程
    pthread_t send_thread, recv_thread;
    pthread_create(&send_thread, NULL, send_msg, NULL);
    pthread_create(&recv_thread, NULL, recv_msg, NULL);
    pthread_join(send_thread, NULL);
    pthread_join(recv_thread, NULL);
}
