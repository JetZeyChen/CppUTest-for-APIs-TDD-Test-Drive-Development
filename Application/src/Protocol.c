
#include "Protocol.h"

uint32_t g_user_interface_buffer[2] = {0};//用户接口消息缓冲数组，为两个32位数据组成
uint8_t g_data_io_buffer[8] = {0};//消息数据在CAN外设底层接收发送缓冲数组
// extern g_message_data_unit_table[][];//FIXME:这个全局变量表引用存在一些问题

/**********************全局消息对象结构体（内涵各种协议定义相关参数）*********************************** */
MessageObject_t g_message_obj[] = {
    {.squence_number = 4.1f, .message_string = MCU_DATA_1,.message_id = MCU_DATA_1, .data_len = 8, .transmit_cycle = 20, \
        .source_ecu = MCU, .can_bus = POW_CAN, .data_field.data_uint_amount = 6,.data_field.uint64_data = 0x00},

    {.squence_number = 4.2f, .message_string = MCU_PUMP_DATA_1,.message_id = MCU_PUMP_DATA_1, .data_len = 8, .transmit_cycle = 20, \
        .source_ecu = MCU, .can_bus = POW_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.5f, .message_string = PDU_DATA_1,.message_id = PDU_DATA_1, .data_len = 8, .transmit_cycle = 100,\
         .source_ecu = PDU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.6f, .message_string = MCU_DATA_2,.message_id = MCU_DATA_2, .data_len = 8, .transmit_cycle = 20, \
        .source_ecu = MCU, .can_bus = POW_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.7f, .message_string = MCU_PUMP_DATA_2,.message_id = MCU_PUMP_DATA_2, .data_len = 8, .transmit_cycle = 20, \
        .source_ecu = MCU, .can_bus = POW_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.11f, .message_string = VCU_DATA_1,.message_id = VCU_DATA_1, .data_len = 8, .transmit_cycle = 500,\
         .source_ecu = VCU, .can_bus = VEH_CAN,.data_field.data_uint_amount = 6,  .data_field.uint64_data = 0x00},

    {.squence_number = 4.12f, .message_string = VCU_DATA_2,.message_id = VCU_DATA_2, .data_len = 8, .transmit_cycle = 100, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.13f, .message_string = VCU_DATA_3,.message_id = VCU_DATA_3, .data_len = 8, .transmit_cycle = 100, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.14f, .message_string = VCU_DATA_4,.message_id = VCU_DATA_4, .data_len = 8, .transmit_cycle = 100, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.15f, .message_string = VCU_DATA_5,.message_id = VCU_DATA_5, .data_len = 8, .transmit_cycle = 500, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.16f, .message_string = VCU_DATA_6,.message_id = VCU_DATA_6, .data_len = 8, .transmit_cycle = 100, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.17f, .message_string = VCU_DATA_7,.message_id = VCU_DATA_7, .data_len = 8, .transmit_cycle = 100,\
         .source_ecu = VCU, .can_bus = VEH_CAN,.data_field.data_uint_amount = 6,  .data_field.uint64_data = 0x00},

    {.squence_number = 4.18f, .message_string = VCU_DATA_8,.message_id = VCU_DATA_8, .data_len = 8, .transmit_cycle = 100, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.19f, .message_string = VCU_DATA_9,.message_id = VCU_DATA_9, .data_len = 8, .transmit_cycle = 100, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},
        
    {.squence_number = 4.21f, .message_string = VCU_DATA_11,.message_id = VCU_DATA_11, .data_len = 8, .transmit_cycle = 100, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.22f, .message_string = DCDC_DATA_1,.message_id = DCDC_DATA_1, .data_len = 8, .transmit_cycle = 500,\
         .source_ecu = DC, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.24f, .message_string = IC_DATA,.message_id = IC_DATA, .data_len = 8, .transmit_cycle = 1000, \
        .source_ecu = IC, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.25f, .message_string = GPS_DATA_1,.message_id = GPS_DATA_1, .data_len = 8, .transmit_cycle = 1000,\
         .source_ecu = GPS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.26f, .message_string = GPS_DATA_2,.message_id = GPS_DATA_2, .data_len = 8, .transmit_cycle = 1000,\
         .source_ecu = GPS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.27f, .message_string = BMS_DATA_1,.message_id = BMS_DATA_1, .data_len = 8, .transmit_cycle = 100,\
         .source_ecu = BMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.28f, .message_string = BMS_DATA_2,.message_id = BMS_DATA_2, .data_len = 8, .transmit_cycle = 1000, \
        .source_ecu = BMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.29f, .message_string = BMS_DATA_3,.message_id = BMS_DATA_3, .data_len = 8, .transmit_cycle = 100,\
         .source_ecu = BMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.30f, .message_string = BMS_DATA_4,.message_id = BMS_DATA_4, .data_len = 8, .transmit_cycle = 1000,\
         .source_ecu = BMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.31f, .message_string = BMS_DATA_5,.message_id = BMS_DATA_5, .data_len = 8, .transmit_cycle = 100, \
        .source_ecu = BMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.32f, .message_string = BMS_DATA_6,.message_id = BMS_DATA_6, .data_len = 8, .transmit_cycle = 1000,\
         .source_ecu = BMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.33f, .message_string = BMS_DATA_7,.message_id = BMS_DATA_7, .data_len = 8, .transmit_cycle = 100, \
        .source_ecu = BMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.34f, .message_string = BMS_DATA_8,.message_id = BMS_DATA_8, .data_len = 8, .transmit_cycle = 100,\
         .source_ecu = BMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.35f, .message_string = BMS_DATA_9,.message_id = BMS_DATA_9, .data_len = 8, .transmit_cycle = 100, \
        .source_ecu = BMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.36f, .message_string = BMS_DATA_10,.message_id = BMS_DATA_10, .data_len = 8, .transmit_cycle = 500, \
        .source_ecu = BMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.37f, .message_string = TMS_DATA_1,.message_id = TMS_DATA_1, .data_len = 8, .transmit_cycle = 500,\
         .source_ecu = TMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.38f, .message_string = VCU_DATA_12,.message_id = VCU_DATA_12, .data_len = 8, .transmit_cycle = 1000, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.39f, .message_string = BMS_DATA_11,.message_id = BMS_DATA_11, .data_len = 8, .transmit_cycle = 1000,\
         .source_ecu = BMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.40f, .message_string = FIRE_DATA,.message_id = FIRE_DATA, .data_len = 8, .transmit_cycle = 1000,\
         .source_ecu = MCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.41f, .message_string = VEHICLE_VIN_DATA,.message_id = VEHICLE_VIN_DATA, .data_len = 8, .transmit_cycle = 65536, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.42f, .message_string = VCU_DATA_13,.message_id = VCU_DATA_13, .data_len = 8, .transmit_cycle = 3000,\
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.43f, .message_string = VCU_DATA_14,.message_id = VCU_DATA_14, .data_len = 8, .transmit_cycle = 3000, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.44f, .message_string = VCU_DATA_15,.message_id = VCU_DATA_15, .data_len = 8, .transmit_cycle = 3000, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.45f, .message_string = VCU_DATA_16,.message_id = VCU_DATA_16, .data_len = 8, .transmit_cycle = 3000,\
         .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.46f, .message_string = VCU_DATA_17,.message_id = VCU_DATA_17, .data_len = 8, .transmit_cycle = 3000,\
         .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.47f, .message_string = VCU_DATA_18,.message_id = VCU_DATA_18, .data_len = 8, .transmit_cycle = 3000, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.48f, .message_string = VCU_DATA_19,.message_id = VCU_DATA_19, .data_len = 8, .transmit_cycle = 3000,\
         .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.49f, .message_string = VCU_DATA_20,.message_id = VCU_DATA_20, .data_len = 8, .transmit_cycle = 3000, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.50f, .message_string = VCU_DATA_21,.message_id = VCU_DATA_21, .data_len = 8, .transmit_cycle = 3000,\
         .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.51f, .message_string = VCU_DATA_22,.message_id = VCU_DATA_22, .data_len = 8, .transmit_cycle = 200, \
        .source_ecu = VCU, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.52f, .message_string = BMS_DATA_12,.message_id = BMS_DATA_12, .data_len = 8, .transmit_cycle = 100,\
         .source_ecu = BMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},

    {.squence_number = 4.53f, .message_string = VCU_DATA_23,.message_id = VCU_DATA_23, .data_len = 8, .transmit_cycle = 500, \
        .source_ecu = BMS, .can_bus = VEH_CAN, .data_field.data_uint_amount = 6, .data_field.uint64_data = 0x00},
};

void transmit_message_call_back(){
    //首先判断是否到达发送周期
    transmit_cycle_timer(NULL,NULL);
    //到达发送周期的进行消息配置

    //发送所有需要发送的邮箱的数据
    transmit_message_function();
}

void receive_message_call_back(){
    //处理所有需要接收数据的邮箱
    receive_message_function();
    //查看收到消息的数据 读取出来然后放入缓存
    //检测是否超时
    receive_cycle_timer(NULL,NULL);
}

void receive_message_time_out_call_back(){
    //接收超时处理,报相应的错误
    check_timeout_function();
}

void update_message_call_back(){

}


//所以对于事件来说需要进行一个优先级分配，事件优先级高的优先响应，提供一个数组
void message_event_priority(MessageHandlerEvent in_queue_event, MessageHandlerEvent* evnet_queue){
    switch (in_queue_event)
    {
    case RX_MESSAGE:
        /* code */
        break;
    
    case TX_MESSAGE:
        /* code */
        break;
    
    default:
        break;
    }
}

//TODO:实现一个消息处理状态机 接收/发送
MessageHandlerState_t message_handler_state_table[4][4] = {
    [RECEIVE] = {
        /******事件**************状态*************动作*****/
        [RX_MESSAGE] = {TRANSMIT,receive_message_call_back}, 
        [TIME_OUT_EVENT] = {TIME_OUT,receive_message_time_out_call_back},
        [UPDATE_EVENT] = {UPDATE,update_message_call_back},
    },

    [TRANSMIT] = {
        [TX_MESSAGE] = {RECEIVE,transmit_message_call_back}, 
        [TIME_OUT_EVENT] = {TIME_OUT,receive_message_time_out_call_back},
        [UPDATE_EVENT] = {UPDATE,update_message_call_back},
    },

    [UPDATE] = {
        [RX_MESSAGE] = {TRANSMIT,receive_message_call_back},
        [TX_MESSAGE] = {RECEIVE,transmit_message_call_back}, 
    },

    [TIME_OUT] = {
        [RX_MESSAGE] = {TRANSMIT,receive_message_call_back}, 
        [TX_MESSAGE] = {RECEIVE,transmit_message_call_back}, 
        [TIME_OUT_EVENT] = {TIME_OUT,receive_message_time_out_call_back},
        [UPDATE_EVENT] = {UPDATE,update_message_call_back},
    },
};

static MessageHandlerState current_state = RECEIVE;//默认为接收状态
MessageHandlerEvent g_message_event;//由于是全局变量，只能接收轮询到该函数这一刻输入的事件
/*消息处理状态机*/
void message_handler_machine(){
    static MessageHandlerState last_event;
    //查状态转移表
    MessageHandlerState_t *transition = &message_handler_state_table[current_state][g_message_event];

    //将当前事件进行记录
    last_event = g_message_event;

    if(transition->p_action_func != NULL){
        //执行动作
        transition->p_action_func();
        //转移状态
        current_state = transition->state;
    }
    else{


    }
}



