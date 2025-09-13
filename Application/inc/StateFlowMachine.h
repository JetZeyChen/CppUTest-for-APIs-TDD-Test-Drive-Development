/** 
 * * @file StateFlowMachine 
 * * @brief 有限状态机函数，用以处理各种状态机流程，包括低压上下电，高压上下电的状态机，主循环状态机，以及错误处理状态机
 * * @author JetzeyChen 
 * * @date 2025/9/10
 * */
#ifndef __STATEFLOWMACHINE_H__
#define __STATEFLOWMACHINE_H__

#include "Protocol.h"

#define VE_STATE_NUM 6
#define VE_EVENT_NUM 12

#define HV_STATE_NUM 5
#define HV_EVENT_NUM 6

#define LV_STATE_NUM 5
#define LV_EVENT_NUM 4

extern uint8_t g_step;
extern uint32_t g_tick;

/************低/高压上下电状态机类型**************** */
typedef enum{
    POWER_OFF,/*下电休眠状态*/
    LOW_VOLTAGE_ON,/*上低压电状态*/
    HIGH_VOLTAGE_ON,/*上高压电状态*/
    HIGH_VOLTAGE_OFF,/*下高压电状态*/
    ACTIVE_POWER_OFF,/*主动放电状态*/
 }VehiclePowerState;/*整车供电状态*/

typedef enum{
    KEY_ON_EVENT,/*钥匙唤醒事件*/
    LV_CHARGE_ON_EVENT,/*充电唤醒事件*/
    LV_POWER_ON_TIME_OUT,/*上电超时事件*/
    LV_POWER_OFF_EVENT,/*整车下电事件*/
}LowVoltagePowerEvent;

typedef struct{
    VehiclePowerState state;
    ActionFunc p_action_func;
}LowVoltageState_t;

typedef enum{
    HV_POWER_ON_TIME_OUT,/*上电超时事件*/
    HV_POWER_OFF_EVENT,/*整车下电事件*/
    HV_CHARGE_ON_EVENT,/*充电唤醒事件*/
    NORMAL_START_EVENT,/*正常行车事件*/
    FAST_POWER_OFF_EVENT,/*快速掉电事件*/
    ACITVE_POWER_OFF_DONE,/*主动放电完成事件*/
}HighVoltagePowerEvent;

typedef struct{
    VehiclePowerState state;
    ActionFunc p_action_func;
}HighVoltageState_t;
/********************************************* */

 /***************整车状态机类型**************** */
  typedef enum{
    ON, /*初始状态*/
    START,/*启动状态*/
    WAIT,/*等待状态*/
    READY,/*行车状态*/
    CHARGE,/*充电状态*/
    OFF,/*整车休眠*/
 }VehicleState;/*整车状态*/

 typedef enum{
    NO_EVENT,/*无事件*/
    KEY_ON,/*钥匙启动*/
    KEY_OFF,/*钥匙关闭*/
    CHARGE_ON,/*充电启动*/
    CHARGE_OFF,/*充电关闭*/
    LOW_VOLTAGE_POWER_ON,/*上低压完成*/
    LOW_VOLTAGE_POWER_OFF,/*下低压完成*/
    HIGH_VOLTAGE_POWER_ON,/*上高压完成*/
    HIGH_VOLTAGE_ON_TIME_OUT,/*高压上电超时*/
    HIGH_VOLTAGE_POWER_OFF,/*下高压完成*/
    L2_ERROR_OCCUR,/*产生二级故障*/
    L3_ERROR_OCCUR,/*产生三级故障*/
 }VehicleEvent;

 typedef struct 
 {
    VehicleState  state;
    ActionFunc p_action_func;
 }StateFlowMachine_t;
 /****************************************** */

void state_flow_machine(void);
void outline_func(void);
#endif
