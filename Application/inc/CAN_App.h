/* 
* @file CAN_App
* @brief  该文件是对底层CAN驱动的一个硬件抽象层HAL
* @author JetzeyChen
* @date  2025/8/28
*/
//硬件抽象层
#ifndef __CAN_APP_H__
#define __CAN_APP_H__

typedef  unsigned short uin8_t;
typedef  unsigned short int uint16_t;
typedef unsigned  int uint32_t;
// #include "can.h"
// #include "gpio.h"
// #include "pin_map.h"
// #include "device.h"

#define POWER_CAN  CANA_BASE// CANA_BASE  
#define VEHICLE_CAN   CANB_BASE//CANB_BASE

// Bit Timing Parameters
#define CANCLOCK            (uint32_t)100000000U
#define BAUDRATE            (uint32_t)250000U//500000U
#define BITTIME             (uint16_t)20U
#define BAUD_PRESCALER      7
#define BAUD_PRESCALER_EXT  0
#define PB1                 15
#define PB2                 7
#define SJW                 3

// CANA,CANB PIN Assignment
#define CANA_RX_PIN GPIO_30_CANA_RX//GPIO_30_CANA_RX
#define CANA_TX_PIN GPIO_31_CANA_TX//GPIO_31_CANA_TX
#define CANB_RX_PIN GPIO_10_CANB_RX//GPIO_10_CANB_RX
#define CANB_TX_PIN GPIO_6_CANB_TX//GPIO_6_CANB_TX
#define CANA_RX     30U   //30
#define CANA_TX     31U  //31
#define CANB_RX     10U//10 //GPIO_10_CANB_RX
#define CANB_TX     6U//6  //GPIO_6_CANB_TX

// #define VCU_ID_MASK1        0x9FF0FFFF //For VCU_DATA_ID 1-9
// #define VCU_ID_MASK2        0x9F0FFFFF //For VCU_DATA_ID 11-12
// #define VCU_ID_MASK3        0x9FF0FFFF //For VCU_DATA_ID 13-22

// PowerCAN MSGID Assignment

// #define MCU_DATA_1_ID       0x1801D0EF
// #define PUMP_DATA_1_ID      0x1802D0EF
// #define PDU_DATA_1_ID       0x1805D0EF
// #define MCU_DATA_2_ID       0x1806D0EF
// #define PUMP_DATA_2_ID      0x1807D0EF
// #define VCU_DATA_1_ID       0x180128D0
// #define VCU_DATA_2_ID       0x180228D0
// #define VCU_DATA_3_ID       0x180328D0
// #define VCU_DATA_4_ID       0x180428D0
// #define VCU_DATA_5_ID       0x180528D0
// #define VCU_DATA_6_ID       0x180628D0
// #define VCU_DATA_7_ID       0x1801EFD0
// #define VCU_DATA_8_ID       0x1802EFD0
// #define VCU_DATA_9_ID       0x1803EFD0
// #define VCU_DATA_11_ID      0x1801F3EF
// #define DCDC_DATA_1_ID      0x1801D08F
// #define INSRUMENTSCLUSTER_DATA 0x1801D028
// #define TERMINAL_ID_MASK    0x9F0FFFFF
// #define TERMINAL_DATA_1_ID  0x1801D0AA
// #define TERMINAL_DATA_2_ID  0x1802D0AA
// #define BATTERY_DATA_1_ID   0x1801EFF3
// #define BATTERY_DATA_2_ID   0x1802EFF3
// #define BATTERY_DATA_3_ID   0x1803EFF3
// #define BATTERY_DATA_4_ID   0x1804EFF3
// #define BATTERY_DATA_5_ID   0x1805EFF3
// #define BATTERY_DATA_6_ID   0x1806EFF3
// #define BATTERY_DATA_7_ID   0x1807EFF3
// #define BATTERY_DATA_8_ID   0x1808EFF3
// #define BATTERY_DATA_9_ID   0x1809EFF3
// #define BATTERY_DATA_10_ID  0x18FF45F
// #define TEMPMANAGEMENT_DATA_1_ID 0x18FFF345
// #define VCU_DATA_12_ID      0x18E1F3EF
// #define BATTERY_DATA_11_ID  0x18E1EFF3
// #define FIRE_DATA_ID        0x18FFF7F6
// #define VEHICLE_VIN_DATA    0x18E1D0EF
// #define VCU_DATA_13_ID      0x1801AAD0
// #define VCU_DATA_14_ID      0x1802AAD0
// #define VCU_DATA_15_ID      0x1803AAD0
// #define VCU_DATA_16_ID      0x1804AAD0
// #define VCU_DATA_17_ID      0x1805AAD0
// #define VCU_DATA_18_ID      0x1806AAD0
// #define VCU_DATA_19_ID      0x1807AAD0
// #define VCU_DATA_20_ID      0x1808AAD0
// #define VCU_DATA_21_ID      0x1809AAD0
// #define VCU_DATA_22_ID      0x1802F3EF
// #define BATTERY_DATA_12_ID  0x188AEFF3
// #define VCU_DATA_23_ID      0x18FF45D0

#define MAIL_BOX_AMOUNT  32
#define RECEIVE_FLAG_MASK 0xFFFF
#define TRANSMIT_FLAG_MASK 0xFF00

#define CANA_TX_MAILBOXES 4 //CANA发送邮箱数量
#define CANA_RX_MAILBOXES 7 //CANA接收邮箱数量
#define CANB_TX_MAILBOXES 12 //CANB发送邮箱数量
#define CANB_RX_MAILBOXES 16 //CANB接收邮箱数量

#define LEN_CANA (CANA_TX_MAILBOXES > CANA_RX_MAILBOXES)? CANA_TX_MAILBOXES : CANA_RX_MAILBOXES
#define LEN_CANB (CANB_TX_MAILBOXES > CANB_RX_MAILBOXES)? CANB_TX_MAILBOXES : CANB_RX_MAILBOXES

/*消息帧格式枚举*/
typedef enum{
    STD11_ID,/*标准帧*/
    EXT29_ID,/*扩展帧*/
}FramType;

/*邮箱类型枚举*/
typedef enum{
	RX_MAILBOX_FILTER,
	RX_MAILBOX_ALL,
	TX_MAILBOX_FILTER,
	TX_MAILBOX_ALL,
}MailBoType;

//底层邮箱结构体，配置的时候用，需要由上层消息对象赋值
typedef struct{
	uint8_t mail_box_number;	//邮箱号 由 序列号赋予
	uint32_t mail_box_id;		//邮箱ID 由 消息ID赋予
	MailBoType mail_box_type;	//邮箱类型由源节点类型与邮箱号判断
	uint32_t filter_mask;		//掩码
}MailBox_t;

typedef enum{
	CAN_FRAME_EXT,
	CAN_FRAME_STD,
}CAN_MsgFrameType;

extern uint32_t g_cana_newdata_flag;//CANA邮箱接收到新数据标志位 一位代表一个邮箱 高16位为发送邮箱 低16位为接收邮箱
extern uint32_t g_canb_newdata_flag;//CANB邮箱接收到新数据标志位 一位代表一个邮箱 高16位为发送邮箱 低16位为接收邮箱

void init_cana_gpio(void);
void init_canb_gpio(void);
void init_power_can(void);
void init_vehicle_can(void);

void config_can_gpio(void);
void read_can_message(uint32_t can, uint32_t mailbox_sequnce, CAN_MsgFrameType frame, uint32_t msg_id, uint32_t *p_data);
void send_can_message(uint32_t can, uint32_t mailbox_sequnce, const uint16_t length, uint32_t* p_data);

// extern __interrupt void canaISR(void);
// extern __interrupt void canbISR(void);
void init_interrupt(void);
void init_can(void);
void changing_msg_oject(uint32_t base, uint32_t objID, uint32_t msgID, uint8_t msgLen);
uint32_t get_mailbox_newdata_flag(uint32_t can);
uint32_t get_mailbox_txpending_flag(uint32_t can);

#endif
