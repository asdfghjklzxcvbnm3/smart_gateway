#include "app_message.h"

/**
 * @brief将字符数组格式的消息数据转换为json格式的消息数据
 * @param chars字符数组格式的消息数据
 * @param chars_len字符数组长度
 * @return json格式的消息数据
 * 1 2 3 xx abcd
 */
char *app_message_charsToJson(char *chars, int chars_len)
{
    // 获取到消息的各部分的长度
    char connect_len = chars[0];
    int id_len = chars[1];
    int data_len = chars[2];
    cJSON *root = cJSON_CreateObject();                    // 创建一个json对象
    cJSON_AddNumberToObject(root, "conn_type", connect_len); // 添加connect字段
    // 读取传入的id数据，添加到json对象中
    char id_str[id_len];
    char data_str[data_len];
    memcpy(id_str, chars+3, id_len);
    // 将提取到的字符串转为 十六进制类型
    char *id_hex_str = app_common_charsToHexstr(id_str, id_len);
    cJSON_AddStringToObject(root, "id", id_hex_str);
    memcpy(data_str, chars + 3 + id_len, data_len);
    // 将提取到的字符串转为 十六进制类型
    char *data_hex_str = app_common_charsToHexstr(data_str, data_len);
    cJSON_AddStringToObject(root, "msg", data_hex_str);
    char *json_str = cJSON_Print(root);
    log_debug("json:%s", json_str);
    cJSON_Delete(root);
    // free(id_str);
    // free(data_str);
    return json_str;
}

/**
 * @brief将json格式的消息数据转换为字符数组格式的消息数据
 * @paramjsonjson格式的消息数据
 * @paramchars_buff用来存储字符数组格式的消息数据的容器（空）
 * @return生成的字符数组的数据长度
 */
int app_message_jsonToChars(char *json, char *chars_buff, int buff_len)
{
    // 先将json字符串解析为json对象
    cJSON *root = cJSON_Parse(json);
    cJSON *connect = cJSON_GetObjectItem(root, "conn_type"); // 获取connect字段
    // 提取字段值
    int connect_len = connect->valueint;
    cJSON *id = cJSON_GetObjectItem(root, "id");
    char *id_hex_str = id->valuestring;
    cJSON *data = cJSON_GetObjectItem(root, "msg");
    char *data_hex_str = data->valuestring;
    // 将十六进制字符串转为普通字符串
    int id_len = 0;
    int data_len = 0;
    char *id_str = app_common_hexstrToChars(id_hex_str, &id_len);
    char *data_str = app_common_hexstrToChars(data_hex_str, &data_len);
    chars_buff[0] = connect_len;
    chars_buff[1] = id_len;
    chars_buff[2] = data_len;
    memcpy(chars_buff + 3, id_str, id_len);
    memcpy(chars_buff + 3 + id_len, data_str, data_len);
    cJSON_Delete(root);
    // free(id_hex_str);
    // free(data_hex_str);
    return id_len + data_len + 3;
}