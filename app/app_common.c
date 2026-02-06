#include <stdlib.h>   // NULL
#include <sys/time.h> // timeval / gettimeofday()
#include "app_common.h"
long app_common_getCurrentTime(void)
{
    struct timeval tv;
    // 获取当前时间
    gettimeofday(&tv, NULL);

    return tv.tv_sec * 1000 + tv.tv_usec / 1000;
    // tv_sec: 秒  tv_usec: 微秒
}
/**
 * @brief字符数组转为对应的十六进制字符串
 * @paramchars字符数组
 * @paramchars_len字符数组长度
 * @return char* 转换生成的十六进制字符串
 */
char *app_common_charsToHexstr(char *chars, int chars_len)
{
    // 计算新的长度
    int char_len = chars_len * 2 + 1;
    // 给新的十六进制字符串分配内存
    char *hex_str = (char *)malloc(char_len);
    for (int i = 0; i < chars_len; i++)
    {
        sprintf(hex_str + i * 2, "%02x", chars[i]);
    }
    hex_str[char_len-1] = '\0';
    return hex_str;
}

/**
 * @brief十六进制字符串转为对应的字符数组
 * @paramhex_str十六进制字符串
 * @paramchars_len接收生成的字符数组长度的指针
 * @return char* 转换生成的字符数组
 */
char *app_common_hexstrToChars(char *hex_str, int *chars_len)
{
    //将十六进制数据转换为了 字符数组
    //首先计算十六进制数据的长度
    int hex_len = strlen(hex_str);
    //十六进制数据的长度是 字符长度的二倍
    *chars_len = hex_len / 2;
    //将十六进制数据拆分  然后转为 十进制字符
    char *chars = (char *)malloc(*chars_len);
    for (int i = 0; i < *chars_len; i++)
    {
        sscanf(hex_str + i * 2, "%02X", (unsigned int *)(chars + i));
    }
    return chars;
}