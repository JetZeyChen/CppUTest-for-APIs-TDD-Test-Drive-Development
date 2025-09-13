/** 
 * * @file Protocol.h 
 * * @brief 该文件是对顶层协议的处理
 * * @author JetzeyChen
 * * @date 创建日期 2025/8/28
 * */
#ifndef  __PROTOCOL_H__
#define  __PROTOCOL_H__
#include "MessageProcess.h"



typedef struct 
{
    uint8_t time_out_flag;//消息对象超时标志
    MessageObject_t* message_object;
    uint8_t update_flag;//更新请求标志位
    MessageUint64Struct message_buffer;//暂存接收到的消息 用于更新数据
}MessageHandler_t;

//消息处理状态机相关的结构体与枚举类型

typedef void (*ActionFunc)(void);

/*消息处理状态枚举*/
typedef enum{
    RECEIVE,/*接收状态*/
    TRANSMIT,/*发送状态*/
    UPDATE,/*变更状态*/
    TIME_OUT,/*超时状态*/
}MessageHandlerState;

typedef enum{
    RX_MESSAGE,/*接收到消息*/
    TX_MESSAGE,/*发送消息*/
    UPDATE_EVENT,/*变更状态*/
    TIME_OUT_EVENT,/*超时状态*/
}MessageHandlerEvent;


typedef struct{
    MessageHandlerState state;
    ActionFunc p_action_func;
}MessageHandlerState_t;

void transmit_message_call_back();
void receive_message_call_back();
void receive_message_time_out_call_back();
void update_message_call_back();

void message_handler_machine();

#endif
