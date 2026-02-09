#if !defined(__APP_DEVICE_H)
#define __APP_DEVICE_H

#include "app_message.h"
#include "app_buffer.h"
#include"pthread.h"
#include "app_device.h"
#include "./log/log.h"
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include "app_pool.h"
#include "app_mqtt.h"
#include "app_common.h"

/**
 * 设备结构体
 */
typedef struct
{
    // 设备文件 接收了下游设备发过来数据的文件
    char *filename;  
    // 文件描述符
    int fd;   
    // 上行缓冲区
    Buffer *up_buffer;
    // 下行缓冲区
    Buffer *down_buffer;
    // 读设备数据的线程
    pthread_t read_thread;
    // 读线程是否运行
    int is_running;

} Device;

/**
 * 初始化设备
 */
Device *app_device_init(char *filename);

/**
 * 启动设备的读线程
 */
int app_device_start();

/**
 * 销毁设备
 */
void app_device_destroy();

#endif // __APP_DEVICE_H