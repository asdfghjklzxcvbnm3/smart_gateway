#include "app_common.h" //需要将app添加到vscode的include路径中
#include "log/log.h"

int main(int argc, char const *argv[])
{
    long time = app_common_getCurrentTime();
    log_debug("time=%ld", time);

    return 0;
}