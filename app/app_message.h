#ifndef __APP_MESSAGE_H__
#define __APP_MESSAGE_H__
#include "cJson/cJson.h"
#include "log/log.h"
#include "string.h"
#include "app_common.h"
#include "stdio.h"
#include "stdlib.h"

/**
* @brief将字符数组格式的消息数据转换为json格式的消息数据
* @param chars字符数组格式的消息数据
* @param chars_len字符数组长度
* @return json格式的消息数据
*
*/
char* app_message_charsToJson(char* chars, int chars_len);

/**
* @brief将json格式的消息数据转换为字符数组格式的消息数据
* @paramjsonjson格式的消息数据
* @paramchars_buff用来存储字符数组格式的消息数据的容器（空）
* @return生成的字符数组的数据长度
*/
int app_message_jsonToChars(char* json, char* chars_buff, int buff_len);



#endif /* __APP_MESSAGE_H__ */