#include "app_buffer.h"
//初始化小缓冲区
static SubBuffer *sub_buffer_init(int total_size)
{
    SubBuffer *sub_buffer=(SubBuffer *)malloc(sizeof(SubBuffer));//结构体空间
    sub_buffer->ptr=(unsigned char *)malloc(total_size);//实际缓冲区空间
    sub_buffer->total_size=total_size;//容器大小
    sub_buffer->len=0;//存储的数据长度 此时没有数据 所以为0
    return sub_buffer;
    
}
/**
 * @brief 初始化缓冲区
 * @param total_size 缓冲区总大小
 * @return 返回缓冲区指针
 */
Buffer *app_buffer_init(int total_size)
{
    //初始化结构体
    //1，初始化大结构体
    Buffer *buffer=(Buffer *)malloc(sizeof(Buffer));
    buffer->sub_buffers[0]=sub_buffer_init(total_size);
    buffer->sub_buffers[1]=sub_buffer_init(total_size);

    buffer->read_index=0;
    buffer->write_index=1;
    pthread_mutex_init(&buffer->read_lock,NULL);
    pthread_mutex_init(&buffer->write_lock,NULL);
    return buffer;
}

/**
 * @brief 释放缓冲区
 * @param buffer 缓冲区指针
 */
void app_buffer_free(Buffer *buffer)
{
    //只要malloc了 就要free
    free(buffer->sub_buffers[0]->ptr);
    free(buffer->sub_buffers[0]);
    free(buffer->sub_buffers[1]->ptr);
    free(buffer->sub_buffers[1]);
    free(buffer);
    //销毁锁
    pthread_mutex_destroy(&buffer->read_lock);
    pthread_mutex_destroy(&buffer->write_lock);
}

/**
 * @brief 向缓冲区写入数据
 * @param buffer 缓冲区指针
 * @param data 要写入的数据
 * @param data_len 数据长度
 * @return 0：成功，-1：失败
 */
int app_buffer_write(Buffer *buffer, char *data, int data_len)
{
    //1，加写锁
    pthread_mutex_lock(&buffer->write_lock);
    //2,拿到写的容器
    SubBuffer *write_sub_buffer=buffer->sub_buffers[buffer->write_index];
    //3,判断容器是否够用
    if(write_sub_buffer->total_size-write_sub_buffer->len<data_len)
    {

        log_error("缓冲区不够用");
        //解锁
        pthread_mutex_unlock(&buffer->write_lock);
        //不够用
        return -1;
    }
    //够用的话 就现写入数据的长度
    write_sub_buffer->ptr[write_sub_buffer->len]=data_len;
    memcpy(write_sub_buffer->ptr+1+write_sub_buffer->len,data,data_len);
    write_sub_buffer->len+=data_len+1;
    //解锁
    pthread_mutex_unlock(&buffer->write_lock);
    return 0;
}
//切换缓冲区
static void switch_buffer(Buffer *buffer)
{
    //加一个写锁 防止写入打断切换
    pthread_mutex_lock(&buffer->write_lock);
    int temp=buffer->read_index;
    buffer->read_index=buffer->write_index;
    buffer->write_index=temp;
    pthread_mutex_unlock(&buffer->write_lock);
    log_debug("切换缓冲区");
}
/**
 * @brief 从缓冲区读取数据
 * @param buffer 缓冲区指针
 * @param data_buf 存储读取数据的容器
 * @param buf_len 容器的大小
 * @return 读取的数据长度
 */
int app_buffer_read(Buffer *buffer, char *data_buf, int buf_len)
{ 
    //加读取锁
    pthread_mutex_lock(&buffer->read_lock);
    //拿读取的容器
    SubBuffer *read_sub_buffer=buffer->sub_buffers[buffer->read_index];
    //判断容器是否为空
    if(read_sub_buffer->len<=0)
    {
      //切换缓冲区容器
        switch_buffer(buffer);
        //切换缓冲区后 重新 获取容器
        read_sub_buffer=buffer->sub_buffers[buffer->read_index];
        //判断容器是否为空
        if(read_sub_buffer->len<=0)
        {
            //无数据
            log_debug("无数据");
            pthread_mutex_unlock(&buffer->read_lock);
            return -1;
        }
    }
    //开始进行读取数据
    //现读取数据的长度
    int data_len=read_sub_buffer->ptr[0];
    //判断读取数据的长度是否大于容器的大小
    if(data_len>buf_len)
    {
        //读取数据长度大于容器大小
        log_debug("读取数据长度大于容器大小");
        pthread_mutex_unlock(&buffer->read_lock);
        return -1;
    }
    //开始读取数据
    memcpy(data_buf,read_sub_buffer->ptr+1,data_len);
    //读取后 将数据前移
    // 参数的 意思 目标位置    从那里开始移动   移动多少
    memmove(read_sub_buffer->ptr,read_sub_buffer->ptr+data_len+1,read_sub_buffer->len-data_len-1);
    //更新长度
    read_sub_buffer->len-=data_len+1;
    //释放锁
    pthread_mutex_unlock(&buffer->read_lock);
    return data_len;
}