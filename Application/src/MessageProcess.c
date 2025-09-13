/************头文件************* */
#include "MessageProcess.h"

/**************宏定义************* */

#define MSG_OBJ_AMOUNT 46

/***************变量声明*********** */
//全局消息对象结构体（内涵各种协议定义相关参数）
extern MessageObject_t g_message_obj[];
extern uint32_t g_user_interface_buffer[];
extern CAN_MsgFrameType g_frame_type;
uint32_t g_receive_timeout_flag[2] = {};
//数据结构分配表-与协议中定义一致
DataUnitStruct g_message_data_unit_table[MESSAGE_OBJ_AMOUNT][8]= { 
   {//MCU_DATA_1 MCU_PUMP_DATA_1
    {.string_id = "mcu_temp",.data_unit_type = DIGITAL_DATA, .start_bit = 0, .bits = 8, .offset = -50, .zoom_factor = 1},
    {.string_id = "motor_temp",.data_unit_type = DIGITAL_DATA, .start_bit = 8, .bits = 8, .offset = -50, .zoom_factor = 1},
    {.string_id = "torque",.data_unit_type = DIGITAL_DATA, .start_bit = 16, .bits = 12, .offset = -2000, .zoom_factor = 1},
    {.string_id = "pahse_current",.data_unit_type = DIGITAL_DATA, .start_bit = 28, .bits = 12, .offset = -2000, .zoom_factor = 1},
    {.string_id = "motor_speed",.data_unit_type = DIGITAL_DATA, .start_bit = 40, .bits = 16, .offset = -10000, .zoom_factor = 1},
    {.string_id = "error",.data_unit_type = ENCODE_DATA, .start_bit = 56, .bits = 8, .offset = 0, .zoom_factor = 1},
   }, 

   {//PDU_DATA_1
    {.string_id = "dc_power_on",.data_unit_type = ENCODE_DATA, .start_bit = 0, .bits = 2, .offset = 0, .zoom_factor = 1},
    {.string_id = "mcu_relay",.data_unit_type = ENCODE_DATA, .start_bit = 2, .bits = 2, .offset = 0, .zoom_factor = 1},
    {.string_id = "main_n_realy",.data_unit_type = ENCODE_DATA, .start_bit = 4, .bits = 2, .offset = 0, .zoom_factor = 1},
    {.string_id = "prechar_realy",.data_unit_type = ENCODE_DATA, .start_bit = 6, .bits = 2, .offset = 0, .zoom_factor = 1},
    {.string_id = "dc_realy",.data_unit_type = ENCODE_DATA, .start_bit = 8, .bits = 2, .offset = 0, .zoom_factor = 1},
    {.string_id = "charg_p_relay",.data_unit_type = ENCODE_DATA, .start_bit = 18, .bits = 2, .offset = 0, .zoom_factor = 1},
    {.string_id = "charg_n_relay",.data_unit_type = ENCODE_DATA, .start_bit = 20, .bits = 2, .offset = 0, .zoom_factor = 1},
    {.string_id = "water_relay",.data_unit_type = ENCODE_DATA, .start_bit = 22, .bits = 2, .offset = 0, .zoom_factor = 1},
   },
};
/************************************硬件邮箱与逻辑消息对象映射表***************************************************** */


//TODO:实现逻辑对象与硬件邮箱的映射关系
//目前想到的一个方案就是，硬件底层读取消息时同时读取ID，使用ID进行连接上下层





/******************************************数据单元处理函数********************************************************* */
/** 
 * * @brief 设置消息单元中的数字数据
 * * @param start_bit 设置数据的起始位
 * * @param bits 数据的位数
 * * @param p_value 数值的指针
 * * @param offset 偏移量
 * * @param p_target 设置的对象地址
 * * @return true/false 
 * * @note  //TODO:偏移量跟缩放因子的处理还是需要完善
 * */
static bool set_digit_massage_unit(uint8_t start_bit,uint8_t bits, uint32_t *p_value, int offset,uint32_t *p_target){
    ASSERT(bits <32);
    check_overflow(start_bit, bits);

    uint8_t n;
    n = get_value_bits(*p_value);

    if(n > bits)
        return false;//value is overflow

    if(offset > 0)//consider the  value offset
        *p_value -= (uint32_t)offset;
    else
        *p_value += (uint32_t)offset;
    
    set_vlaue_2_target(start_bit, bits, *p_value, p_target);
    
    return true;
}

/** 
 * * @brief 设置消息单元中的开关信号数据
 * * @param start_bit 设置数据的起始位
 * * @param value 数值 = 0/1
 * * @param p_target 设置的对象地址
 * * @return true/false 
 * * @note  开关信号量只有1bit，且数值为0/1.
 * */
static bool set_switch_message_unit(uint8_t start_bit, SwitchSignal value,uint32_t *p_target){
    check_overflow(start_bit, 1);
    set_vlaue_2_target(start_bit, 1, value, p_target);
    return true;
}

/** 
 * * @brief 设置消息单元中的编码数据
 * * @param start_bit 设置数据的起始位
 * * @param bits 数据的位数
 * * @param p_value 数值的指针
 * * @param p_target 设置的对象地址
 * * @return true/false 
 * * @note  具有多种不同的编码数据，错误编码，挡位编码，模式编码等等//TODO:消息类型处理目前还没有完善，方案1：查表获取，方案2：根据输入的值自行判断
 * */
static bool set_encode_message_unit(uint8_t start_bit, uint8_t bits, EncodeDataType encode_type, uint32_t *p_value, uint32_t *p_target){
    check_overflow(start_bit, bits);
    switch (encode_type)
    {
    case ERRORCODE:
                if(*p_value < 0 || (*p_value > 14 && *p_value < 21) || (*p_value > 28 && *p_value < 35) ||  (*p_value > 41 && *p_value < 51) || *p_value > 51)
                    return false;
                set_vlaue_2_target(start_bit, bits, *p_value , p_target);
        break;

    case OTHERS:
                set_vlaue_2_target(start_bit, bits, *p_value , p_target);
        break;

    default:
            set_vlaue_2_target(start_bit, bits, *p_value , p_target);
        break;
    }
    return true;
}

/** 
 * * @brief 将读取到的数据值赋值到数据单元
 * * @param p_data_indicator 数据指示器，数据单元结构体指针，内部包含数据单元的相关说明
 * * @param p_source 源数据指针
 * * @param p_destination 设置的目标指针
 * * @return void
 * * @note None 
 * */
static void set_data_2_unit(DataUnitStruct* p_data_indicator, uint32_t* p_source, uint32_t* p_destination){
    switch (p_data_indicator->data_unit_type)
    {
    case DIGITAL_DATA:
            set_digit_massage_unit(p_data_indicator->start_bit, p_data_indicator->bits,p_source,p_data_indicator->offset,p_destination);
        break;

    case SWITCH_SIGNAL:
            set_switch_message_unit(p_data_indicator->start_bit, *p_source, p_destination);
        break;

    case ENCODE_DATA:
            set_encode_message_unit(p_data_indicator->start_bit, p_data_indicator->bits, 0, p_source, p_destination);
        break;
    }
}


/** 
 * * @brief 获取消息单元中的数据 
 * * @param string 读取单元的字符串ID，易于得知读取的单元是什么内容
 * * @param p_data_indicator 数据指示器，数据单元结构体指针，内部包含数据单元的相关说明
 * * @param p_source 源数据指针
 * * @param p_destination 设置的目标指针
 * * @return 读取的数据
 * * @note None 这样子一层封装好像没有太大用处，会增加函数调用的栈内存开销
 * */
uint32_t inline get_data_from_uint(char* string, DataUnitStruct* p_data_indicator, uint32_t* p_source){
    uint32_t temp = 0;
    if(string == p_data_indicator->string_id)
        temp = get_vlaue_from_target(p_data_indicator->start_bit,p_data_indicator->bits,p_source);
    return temp;
}

/** 
 * * @brief 将读取到的数据值赋值到消息对象结构中
 * * @param string 加载单元的字符串ID，易于得知写入是什么单元
 * * @param p_data_indicator 数据指示器，数据单元结构体指针，内部包含数据单元的相关说明
 * * @param p_source 源数据指针
 * * @param p_destination 设置的目标指针
 * * @return ture/false
 * * @note None 
 * */
bool inline load_data_2_message_obj(char* string, DataUnitStruct* p_data_indicator, uint32_t* p_source, uint32_t* p_destination){
    if(string != p_data_indicator->string_id)
        return false;
    set_data_2_unit(p_data_indicator,p_source,p_destination);
    return true;
 }

/** 
 * * @brief 将整个消息结构赋值给消息对象存储的消息结构
 * * @param message 消息数据结构体
 * * @param unit_number 设置的单元数量 
 * * @param p_source 源数据指针
 * * @return void
 * * @note 该处理是对整个消息对象的全部消息单元进行覆盖
 * */
void inline cover_data_2_message_obj(MessageObject_t message, uint32_t* p_source){
        message.data_field.uint64_data.part1 = *p_source;
        p_source++;
        message.data_field.uint64_data.part2 = *p_source;
 }

/** 
 * * @brief 获取消息对象结构中的数据 
 * * @param message 消息数据结构体
 * * @param p_destination 存储的目标指针->64为抽象数据结构体
 * * @return void
 * * @note 该处理是将整个消息对象的全部消息单元复制到目标 
 * */ 
void inline copy_data_from_message_obj(MessageObject_t message, uint32_t* p_destination){
       *p_destination = message.data_field.uint64_data.part1; 
        p_destination++;
       *p_destination = message.data_field.uint64_data.part2;
}
/*********************************消息处理函数****************************************************** */
//TODO：新方案，使用DMA然后配置DMA中断对消息的处理！！！！！
/** 
 * * @brief 接收消息处理函数 
 * * @return void
 * * @note 
 * */ 
void receive_message_function(){
    uint8_t i = 0;
    uint16_t temp = 0;
    /*如果没有接收到消息*/
    if((g_cana_newdata_flag >> 16 == 0x00) && \
            (g_canb_newdata_flag >> 16 == 0x00)){
        return;
    }
    
    /*****CANA接收****/
    if((g_cana_newdata_flag >> 16 != 0x00)){
        temp = g_cana_newdata_flag >> 16;
        for(i = 0; i < 16; i++){
            /*轮询处理接收到的邮箱*/
            if(!(temp & 0x01)){
                continue;
            }
            else{
                /*覆盖数据到全局消息对象结构体的缓存*/
                read_can_message(g_message_obj[i].can_bus,i,g_frame_type, g_message_obj[i].message_id,\
                    &g_message_obj[i].data_field.uint64_data.part1);
                cover_data_2_message_obj(g_message_obj[i],g_user_interface_buffer);//FIXME:目前值对消息对象0进行操作，在完成逻辑对象与硬件邮箱映射后需要进行调整
                temp >>= 1;
            }
        }
    }

    /*****CANB接收****/
    if((g_canb_newdata_flag >> 16 != 0x00)){
        temp = g_canb_newdata_flag >> 16;
        for(i = 0; i < 16; i++){
            /*轮询处理接收到的邮箱*/
            if(!(temp & 0x01)){
                continue;
            }
            else{
                /*覆盖数据到全局消息对象结构体的缓存*/
                read_can_message(g_message_obj[i].can_bus,i,g_frame_type, g_message_obj[i].message_id,\
                    &g_message_obj[i].data_field.uint64_data.part1);
                cover_data_2_message_obj(g_message_obj[0],g_user_interface_buffer);
                temp >>= 1;
            }
        }
    }
}

/** 
 * * @brief 发送消息处理函数 
 * * @return void
 * * @note 
 * */ 
void transmit_message_function(){
    uint8_t i = 0;
    uint16_t temp = 0;
    /*如果没有需要发送的消息*/
    if((g_cana_newdata_flag & RECEIVE_FLAG_MASK == 0x00) && \
            (g_canb_newdata_flag & RECEIVE_FLAG_MASK == 0x00)){
        return;
    }
    
    /*****CANA发送****/
    if((g_cana_newdata_flag & RECEIVE_FLAG_MASK != 0x00)){
        temp = g_cana_newdata_flag & RECEIVE_FLAG_MASK;
        for(i = 0; i < 16; i++){
            /*轮询处理接收到的邮箱*/
            if(!(temp & 0x01)){
                continue;
            }
            else{
                /*覆盖数据到全局消息对象结构体的缓存*/
                copy_data_from_message_obj(g_message_obj[i],g_user_interface_buffer);
                send_can_message(g_message_obj[i].can_bus,g_message_obj[i].message_id,g_message_obj[i].data_len,g_user_interface_buffer);
                temp >>= 1;
            }
        }
    }

    /*****CANB发送****/
    if((g_canb_newdata_flag & RECEIVE_FLAG_MASK != 0x00)){
        temp = g_canb_newdata_flag & RECEIVE_FLAG_MASK;
        for(i = 0; i < 16; i++){
            /*轮询处理接收到的邮箱*/
            if(!(temp & 0x01)){
                continue;
            }
            else{
                /*覆盖数据到全局消息对象结构体的缓存*/
                copy_data_from_message_obj(g_message_obj[i],g_user_interface_buffer);
                send_can_message(g_message_obj[i].can_bus,g_message_obj[i].message_id,g_message_obj[i].data_len,g_user_interface_buffer);
                temp >>= 1;
            }
        }
    }
}

/** 
 * * @brief 消息对象数据更新函数 
 * * @param 
 * * @param 
 * * @return void
 * * @note 
 * */ 
void update_message_function(){//FIXME:当前的变更逻辑还未完成
    uint8_t i = 0;
    uint16_t temp = 0;
    /*如果数据更新标志位置起*/
    if((g_cana_newdata_flag >> 16 == 0x00) && \
            (g_canb_newdata_flag >> 16 == 0x00)){
        return;
    }
    //对需要更新数据的对象进行数据覆写
    //if(需要更新的标志对应的对象)
        //cover_data_2_message_obj();//直接进行复写
}

/** 
 * * @brief 发送消息周期定时函数 
 * * @param 
 * * @param 
 * * @return void
 * * @note 
 * */ 
void transmit_cycle_timer(uint32_t new_tick,MessageObject_t* msg_obj){
    uint8_t i = 0;
    static uint16_t tick_interval_integrade = 0;//累积计数间隔 假设单位1ms/tick
    static uint16_t last_tick = 0; //上一次tick计数值
    uint16_t tick_temp = 0;
    uint16_t tick_interval = new_tick - last_tick;
    for(i = 0;i < MSG_OBJ_AMOUNT; i++){
        tick_temp = tick_interval_integrade % msg_obj[i].transmit_cycle;
        if(tick_interval + tick_temp >= msg_obj[i].transmit_cycle){
            if((msg_obj[i].message_id & DA_MASK) >> 16 == MCU){
                /*******如果目标地址是MCU就是POW_CAN***** */
                g_cana_newdata_flag |= 1 << i;
            }
            else{
                g_canb_newdata_flag |= 1 << i;
            }
        }
    }
}
/** 
 * * @brief 接收消息周期定时函数 
 * * @param 
 * * @param 
 * * @return void
 * * @note 
 * */ 
void receive_cycle_timer(uint32_t new_tick,MessageObject_t* msg_obj){
    uint8_t i = 0;
    static uint16_t tick_interval_integrade = 0;//累积计数间隔 假设单位1ms/tick
    static uint16_t last_tick = 0; //上一次tick计数值
    uint16_t tick_temp = 0;
    uint16_t tick_interval = new_tick - last_tick; 
    for(i = 0;i < MSG_OBJ_AMOUNT; i++){
        tick_temp = tick_interval_integrade % msg_obj[i].transmit_cycle;//FIXME:存在一定的问题导致
        if(tick_interval + tick_temp >= msg_obj[i].transmit_cycle){
            /*******如果目的地址是VCU***** */
            if((msg_obj[i].message_id & DA_MASK) >> 16 == VCU){
                if(!get_vlaue_from_target(i,1,&g_cana_newdata_flag))
                {                         
                    set_vlaue_2_target(i,1,1,g_receive_timeout_flag);
                }
            }
            else{

            }
        }
    }
}

/** 
 * * @brief 消息超时处理函数 
 * * @param 
 * * @param 
 * * @return void
 * * @note 
 * */ 
void check_timeout_function(){
    uint8_t i = 0;
    for(i = 0;i < MSG_OBJ_AMOUNT; i++){
       // g_receive_timeout_flag; 根据标志位发送故障码
        //TODO:报文超时故障上报待完善
 
    }
}
