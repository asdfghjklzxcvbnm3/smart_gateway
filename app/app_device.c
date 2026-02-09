#include "app_device.h"
Device *device = NULL;
/**
 * 初始化设备
 */
Device *app_device_init(char *filename)
{
    // 首先给结构体分配内存
    device = (Device *)malloc(sizeof(Device));
    // 对结构体成员进行初始化
    device->filename = filename;
    device->fd = open(filename, O_RDWR);
    device->down_buffer = app_buffer_init(1024);
    device->up_buffer = app_buffer_init(1024);
    device->is_running = 0;
    // 初始化其他模块
    app_mqtt_init();
    app_pool_init(1024);
    return device;
}
void *app_device_read(void *arg)
{
    // 读取串口的数据
    // 只有在启动后才会不断的检测串口的数据
    while (device->is_running == 1)
    {
        // 创建一个临时缓冲区
        char buf[256];
        // 将串口的数据读取到 临时缓冲区中
        int len = read(device->fd, buf, 256);
        if (len > 0)
        {
            // 然后将临时缓冲区中的数据存储到上行缓冲区中
            app_buffer_write(device->up_buffer, buf, len);
            // 写入后 再从双缓冲区中读取数据并发送到mqtt中
            int read_len = app_buffer_read(device->up_buffer, buf, 256);
            // 将数据再转换为json格式
            // 发送到mqtt中
            char *json = app_message_charsToJson(buf, read_len);
            app_mqtt_send(json);
            free(json);
            log_info("发送数据成功");
        }
    }
}
int app_device_handle_mqtt_message()
{
}
/**
 * 启动设备的读线程
 */
int app_device_start()
{
    if (device->is_running == 1)
    {
        log_error("设备已经启动");
        return -1;
    }
    device->is_running = 1;
    // 创建一个线程 用来一直检测串口中是否有内容
    pthread_create(&device->read_thread, NULL, app_device_read, NULL);
    // 注册一个mqtt回调函数来接收并处理接收到的数据
    app_mqtt_registerRecvCallback(app_device_handle_mqtt_message);
    return 0;
}

/**
 * 销毁设备
 */
void app_device_destroy();