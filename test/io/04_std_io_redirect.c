#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

/**
 * 标准输出重定向
 */
//
int main(int argc, char const *argv[])
{
    // 关闭标准输出和标准错误输出
    //将这两个关闭后 其宏定义仍然存在 但是因为其已经被关闭 
    //所以 新打开的文件描述符会覆盖掉原来的 就是从 1开始分配 也就是标准输出的位置此时就是新打开的文件 2也是标准错误输出的位置
    close(STDERR_FILENO);
    close(STDOUT_FILENO);
    
    // 将标准输出重定向到特定正常日志文件
    open("std.log", O_CREAT | O_RDWR | O_APPEND, 0644);
    
    // 将标准错误输出重定向到特定错误日志文件
    open("err.log", O_CREAT | O_RDWR | O_APPEND, 0644);

    // 利用STDIN_FILENO读取终端输入
    char input_name2[10];
    ssize_t size = read(STDIN_FILENO, input_name2, 10);
    printf("STDIN_FILENO输入内容: %s", input_name2);
    
    // 利用STDOUT_FILENO向终端输出
    char *str = "STDOUT_FILENO输出内容\n";
    write(STDOUT_FILENO, str, strlen(str));
    
    // 利用STDERR_FILENO向终端输出
    char *str2 = "STDERR_FILENO输出内容\n";
    write(STDERR_FILENO, str2, strlen(str2));
    
    return 0;
}