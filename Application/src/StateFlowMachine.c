#include "StateFlowMachine.h"

//VCU逻辑判断状态机

extern MessageHandlerEvent g_message_event;
VehicleEvent g_state_flow_event;//整车状态机事件
LowVoltagePowerEvent g_lv_event;//低压状态机事件
HighVoltagePowerEvent g_hv_event;//高压状态机事件

/** 
 * * @brief 状态流事件优先级处理函数 
 * * @param in_queue_event 新增入列事件，如果该事件优先级比其他的都要高那么先响应
 * * @param evnet_queue 事件队列
 * * @return void
 * * @note 
 * */ 
VehicleEvent state_flow_event_priority(VehicleEvent in_queue_event, VehicleEvent* evnet_queue){
    VehicleEvent urgent_event;
    switch (in_queue_event)
    {
    case L3_ERROR_OCCUR://最高优先级直接覆盖
                urgent_event = in_queue_event;
        break;
    
    case L2_ERROR_OCCUR:
                if(*evnet_queue > in_queue_event)
                    urgent_event = *evnet_queue;//FIXME:如果这个高优先级的事件一直没有清除，那就是死循环了
        break;
    
    default:
        break;
    }
    return urgent_event;
}
/***********************************动作函数************************************** *///TODO:完成动作函数
//注:动作函数本身由相关的事件触发，但是动作函数又可以产生相应的事件，所以事件与动作直接会产生互耦关系，这一点需要重点关注事件流！！！！
/** 
 * * @brief 上低压电动作函数 
 * * @return void
 * * @note 
 * */ 
void func(){


}








/******************************************************************************* */
/*********************************状态机函数************************************ */
/*低压上下电状态机流程表*/
LowVoltageState_t low_voltage_machine_table[LV_STATE_NUM][LV_EVENT_NUM] = {
        [POWER_OFF] = {
            /******事件**************状态*************动作*****/
            [KEY_ON_EVENT] = {LOW_VOLTAGE_ON, NULL},
            [LV_CHARGE_ON_EVENT] = {LOW_VOLTAGE_ON,NULL},
            [LV_POWER_ON_TIME_OUT] = {HIGH_VOLTAGE_OFF, NULL},
        },

        [LOW_VOLTAGE_ON] = {
            /******事件**************状态*************动作*****/
            [LV_POWER_OFF_EVENT] = {POWER_OFF, NULL},
        },
};
/** 
 * * @brief 低压上下电状态机处理函数 
 * * @return void
 * * @note 注意输入事件的全局变量对状态转换的影响
 * */ 
void low_voltage_machine(void){
    static  VehiclePowerState current_state;
    static LowVoltagePowerEvent last_event;
    //查状态转移表
    LowVoltageState_t *transition = &low_voltage_machine_table[current_state][g_lv_event];

    //将当前事件进行记录
    last_event = g_lv_event;

    if(transition->p_action_func != NULL){
        //执行动作
        transition->p_action_func();
        //转移状态
        current_state = transition->state;
    }
    else{
    }
}

/*高压上下电状态机流程表*/
HighVoltageState_t high_voltage_machine_table[HV_STATE_NUM][HV_EVENT_NUM] = {
        [HIGH_VOLTAGE_ON] = {
            /******事件**************状态*************动作*****/
            [HV_POWER_ON_TIME_OUT] = {HIGH_VOLTAGE_OFF, NULL},
        },

        [HIGH_VOLTAGE_OFF] = {
            [HV_POWER_ON_TIME_OUT] = {HIGH_VOLTAGE_OFF, NULL},
            [KEY_ON_EVENT] = {HIGH_VOLTAGE_ON, NULL},
            [NORMAL_START_EVENT] = {HIGH_VOLTAGE_ON,NULL},
            [FAST_POWER_OFF_EVENT] = {ACTIVE_POWER_OFF,NULL},
        },

        [ACTIVE_POWER_OFF] = {//主动放电状态
            [ACITVE_POWER_OFF_DONE] = {HIGH_VOLTAGE_OFF, NULL},
            [KEY_ON_EVENT] = {HIGH_VOLTAGE_OFF, NULL},
            [NORMAL_START_EVENT] = {HIGH_VOLTAGE_ON, NULL},
        },
};

/** 
 * * @brief 高压上下电状态机处理函数 
 * * @return void
 * * @note 注意输入事件的全局变量对状态转换的影响
 * */ 
void high_voltage_machine(void){
    static VehiclePowerState current_state;
    static HighVoltagePowerEvent last_event;
    //查状态转移表
    HighVoltageState_t *transition = &high_voltage_machine_table[current_state][g_hv_event];

    //将当前事件进行记录
    last_event = g_hv_event;

    if(transition->p_action_func != NULL){
        //执行动作
        transition->p_action_func();
        //转移状态
        current_state = transition->state;
    }
    else{
    }
}

/** 
 * * @brief 行车动力状态机处理函数 
 * * @return void
 * * @note 注意输入事件的全局变量对状态转换的影响
 * */ 



/*整车状态机流程表*/
StateFlowMachine_t state_flow_machine_table[VE_STATE_NUM][VE_EVENT_NUM] = {
        [ON] = {/*初始化状态*/
            /******事件**************状态*************动作*****/
            [LOW_VOLTAGE_POWER_ON] = {START, NULL},/*响应上低压事件-->执行动作指向的函数，然后跳转到START状态*/
            [KEY_OFF] = {OFF, NULL},
            [CHARGE_ON] = {CHARGE, NULL},
        },

        [START] = {
            [KEY_OFF] = {START, NULL},
            [CHARGE_ON] = {CHARGE, NULL},
            [HIGH_VOLTAGE_POWER_ON] = {READY, NULL},/*上高压事件完成即进入Ready状态*/
            [L3_ERROR_OCCUR] = {WAIT, NULL},
        },

        [WAIT] = {/*等待状态，为车辆状态机中间待处理状态*/
            [KEY_OFF] = {OFF, NULL},
            [CHARGE_ON] = {CHARGE, NULL},
        },

        [READY] = {
            [KEY_OFF] = {START, NULL},
            [CHARGE_OFF] = {ON, NULL},
        },

        [OFF] = {
            [KEY_ON] = {ON, NULL},
            [CHARGE_ON] = {CHARGE, NULL},
        },

        [CHARGE] = {
            [CHARGE_OFF] = {WAIT, NULL},
        },
};
/** 
 * * @brief 整车状态机处理函数 
 * * @return void
 * * @note 注意输入事件的全局变量对状态转换的影响
 * */ 
void state_flow_machine(void){
    static VehicleState current_state;
    static VehicleEvent last_event;
    //查状态转移表
    StateFlowMachine_t *transition = &state_flow_machine_table[current_state][g_state_flow_event];

    //将当前事件进行记录
    last_event = g_state_flow_event;

    if(transition->p_action_func != NULL){
        //执行动作
        transition->p_action_func();
        //转移状态
        current_state = transition->state;
    }
    else{
    }
}

uint8_t g_step = 0;
uint32_t g_tick = 0;
/** 
 * * @brief 外框架状态机处理函数 
 * * @return voidvoid outline_func(void)
 * * @note 在main函数的死循环中调用
 * */ 
void outline_func(void){

    //step 的赋值在CPUtimer中断中 严格把控每个处理的运行时间 需要仿真验证
    if(g_tick == 0){//100M时钟一个时钟周期是10ns 一个指令周期平均等于4给机器周期，所以1tick约为100ns 2ms = 200ticks
        g_step++;
        g_tick = 200;
    }
    
    switch (g_step)
    {
    case 1:
            //接收CAN报文
            g_message_event = RX_MESSAGE;//由上层下发指令
            message_handler_machine();
        break;

    case 2:
            //读取内部AI DI
        break;

    case 3:
            //整车状态策略控制
            state_flow_machine();
        break;

    case 4:
            //故障处理
            //DO输出
        break;

    case 5:
            //发送CAN报文
            g_message_event = TX_MESSAGE;
            message_handler_machine();
        break;

    default:
            g_step = 1;
        break;
    }


}


