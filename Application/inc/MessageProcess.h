/** 
 * * @file MessageProcess.h 
 * * @brief 该文件用于实现消息对象处理的API
 * * @author 作者 
 * * @date 创建日期 2025/9/9
 * */

 #ifndef __MESSAGE_PROCESS_H__
 #define __MESSAGE_PROCESS_H__

 #include "DataProcessAPI.h"

 #define MESSAGE_OBJ_AMOUNT 46
#define DA_MASK 0xFF00 //目标地址掩码
//MCU error code
typedef  enum {
    NoError,                //0
    OverCurrent,            //1
    OverVoltage,            //2
    MCU_OverHeat_Shutdown,  //3
    WaveByWave_CurrentLimiting,//4
    Motor_PhaseCurrent_Loss,//5
    StorageError,           //6
    Abnormal_Current,       //7
    EncoderError,           //8
    HighVoltage_MotherLine_UnderVoltage,//9
    Automatic_Detection_Timeout,        //10
    Motor_OverHeat_Shutdown,            //11
    Controller_PowerSupply_OverVoltage, //12
    Controller_PowerSupply_UnderVoltage,//13
    Motor_ShortCircuit_ToGround,        //14
    Motor_ExccesiveSpeed = 21,
    SpeedDeviation_Ultralimit,          //22
    CAN_ReceiveMassage_Timeout,         //23
    CAN_Communication_Pause,            //24
    Illegal_Reversing,                  //25
    AcceleratorPadal_SignalAbnormal,    //26
    Motor_Lockedroter,                  //27
    Acceleration_Overspeed,             //28
    Motor_TuningFailed = 35,            
    MCU_Overload_LowerPower,            //36
    Motor_Overload_LowerPower,          //37
    Motor_TemperatureSensor_Error,      //38
    MCU_OverHeat_Alarm,                 //39
    Motor_OverHeat_Alarm,               //40
    Motor_LauchFailed,                  //41
    CAN_TransmitMessage_Timeout = 51,
}ErrorCode;

typedef enum{
    SwitchOff,
    SwitchON,
    Conglutination,
    NoEffect,
}RelayStatus;


typedef enum{
    OPEN,
    CLOSED,
}SwitchSignal;

typedef enum{
    ERRORCODE,
    OTHERS,
}EncodeDataType;

typedef struct{
	uint32_t part1;
	uint32_t part2;	
}MessageUint64Struct;

//消息处理层
typedef struct{
	uint8_t data_uint_amount;//记录数据单元个数
	DataUnitStruct* data_uint;//如何实现动态分配
    MessageUint64Struct uint64_data;
}MessageDataSturct;

typedef enum{//消息对象源自哪个ECU枚举类型 该方案也可以用数组的形式
	VCU = 0xD0,//
	MCU = 0xEF,
	OBC = 0xE5,	
	MTPO ,//多合一
	PDU ,
	BMS = 0xF3,
	EPS = 0xA8,
	DC = 0x8F,
	GPS = 0xAA,
	TMS = 0x45,
	FIRE,
	AC = 0xD4,//空调
	IC = 0x28,//仪表
	//还有就继续添加
}SourceECUType;

typedef enum{//CAN 总线类型枚举
	// VEHICLE_CAN,
	// POWER_CAN,
    VEH_CAN,
	POW_CAN,
}CANBusType;

/***********避免占用内存可以使用宏定义********* */
typedef enum{//消息字符ID枚举类型
	MCU_DATA_1 = 0x1801D0EF,//0x1801D0EF
	MCU_PUMP_DATA_1 = 0x1802D0EF,//0x1802D0EF
	PDU_DATA_1 = 0x1805D0EF,//0x1805D0EF
    MCU_DATA_2 = 0x1806D0EF,//0x1806D0EF
    MCU_PUMP_DATA_2 = 0x1807D0EF,//0x1807D0EF
    VCU_DATA_1 = 0x180128D0,//0x180128D0
    VCU_DATA_2 = 0x180228D0,//0x180228D0
    VCU_DATA_3 = 0x180328D0,//0x180328D0
    VCU_DATA_4 = 0x180428D0,//0x180428D0
    VCU_DATA_5 = 0x180528D0,//0x180528D0
    VCU_DATA_6 = 0x180628D0,//0x180628D0
    VCU_DATA_7 = 0x1801EFD0,//0x1801EFD0
    VCU_DATA_8 = 0x1802EFD0,//0x1802EFD0
    VCU_DATA_9 = 0x1803EFD0,//0x1803EFD0
    VCU_DATA_11 = 0x1801F3EF,//0x1801F3EF
    DCDC_DATA_1 = 0x1801D08F,//0x1801D08F
    IC_DATA = 0x1801D028,//0x1801D028
    GPS_DATA_1 = 0x1801D0AA,//0x1801D0AA
    GPS_DATA_2 = 0x1802D0AA,//0x1802D0AA
    BMS_DATA_1 = 0x1801EFF3,//0x1801EFF3
    BMS_DATA_2 = 0x1802EFF3,//0x1802EFF3
    BMS_DATA_3 = 0x1803EFF3,//0x1803EFF3
    BMS_DATA_4 = 0x1804EFF3,//0x1804EFF3
    BMS_DATA_5 = 0x1805EFF3,//0x1805EFF3
    BMS_DATA_6 = 0x1806EFF3,//0x1806EFF3
    BMS_DATA_7 = 0x1807EFF3,//0x1807EFF3
    BMS_DATA_8 = 0x1808EFF3,//0x1808EFF3
    BMS_DATA_9 = 0x1809EFF3,//0x1809EFF3
    BMS_DATA_10 = 0x18FF45F,//0x18FF45F
    TMS_DATA_1 = 0x18FFF345,//0x18FFF345
    VCU_DATA_12 = 0x18E1F3EF,//0x18E1F3EF
    BMS_DATA_11 = 0x18E1EFF3,//0x18E1EFF3
    FIRE_DATA = 0x18FFF7F6,//0x18FFF7F6
    VEHICLE_VIN_DATA = 0x18E1D0EF,//0x18E1D0EF
    VCU_DATA_13 = 0x1801AAD0,//0x1801AAD0
    VCU_DATA_14 = 0x1802AAD0,//0x1802AAD0
    VCU_DATA_15 = 0x1803AAD0,//0x1803AAD0
    VCU_DATA_16 = 0x1804AAD0,//0x1804AAD0
    VCU_DATA_17 = 0x1805AAD0,//0x1805AAD0
    VCU_DATA_18 = 0x1806AAD0,//0x1806AAD0
    VCU_DATA_19 = 0x1807AAD0,//0x1807AAD0
    VCU_DATA_20 = 0x1808AAD0,//0x1808AAD0
    VCU_DATA_21 = 0x1809AAD0,//0x1809AAD0
    VCU_DATA_22 = 0x1802F3EF,//0x1802F3EF
    BMS_DATA_12 = 0x188AEFF3,//0x188AEFF3
    VCU_DATA_23 = 0x18FF45D0,//0x18FF45D0
}MessageStringIDType;


/*这里作为最顶层的消息对象结构体 由于是抽象数据对象 所以与协议定义的数量一致*/
typedef struct {
    float squence_number;//序列号
    MessageStringIDType message_string;//消息字符ID
    uint32_t message_id;//消息帧是扩展至还是标准帧 需要通过ID自动判断
    uint8_t data_len;   //数据长度
    uint16_t transmit_cycle;//发送周期
    SourceECUType source_ecu;//源节点类型
    CANBusType can_bus; //总线类型
    MessageDataSturct data_field;//报文结构的数据存储部分
}MessageObject_t;

void receive_message_function();
void transmit_message_function();
void update_message_function();
void transmit_cycle_timer(uint32_t new_tick,MessageObject_t* msg_obj);
void receive_cycle_timer(uint32_t new_tick,MessageObject_t* msg_obj);
void check_timeout_function();
#endif
