#include "CAN_App.h"
#include "MessageProcess.h"
#include "DataProcessAPI.h"

/*******邮箱分配结构体全局变量表**********/
MailBox_t g_cana_mailboxes[][LEN_CANA] = {
  {
    /******************动力CAN发送邮箱************** */
    {.mail_box_type = TX_MAILBOX_ALL,.mail_box_number = 1,.mail_box_id = 0x00,},//通用发送邮箱
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 2,.mail_box_id = VCU_DATA_7,},
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 3,.mail_box_id = VCU_DATA_8,},
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 4,.mail_box_id = VCU_DATA_9,},
    
  },
  {
    /******************动力CAN接收邮箱************** */
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 17,.mail_box_id = MCU_DATA_1,},//来自MCU 20MS
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 18,.mail_box_id = MCU_PUMP_DATA_1,},//来自MCU 20MS
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 19,.mail_box_id = MCU_DATA_2,},//来自MCU 20MS
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 20,.mail_box_id = MCU_PUMP_DATA_2,},//来自MCU 20MS
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 21,.mail_box_id = PDU_DATA_1,},//来自MCU 100MS
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 22,.mail_box_id = BMS_DATA_12,},//来自MCU 发往BMS 100MS
    {.mail_box_type = RX_MAILBOX_ALL,.mail_box_number = 32,.mail_box_id = 0x00,},//通用接收邮箱
  },
};
MailBox_t g_canb_mailboxes[][LEN_CANB] = {
  {
    /******************整车CAN发送邮箱************** */
    {.mail_box_type = TX_MAILBOX_ALL,.mail_box_number = 1,.mail_box_id = 0x00,},//通用发送邮箱
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 2,.mail_box_id = VCU_DATA_11,},//发送给BMS 100MS
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 3,.mail_box_id = VCU_DATA_22,},//发送到BMS 200MS
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 4,.mail_box_id = VCU_DATA_2,},//VCU_DATA_3, 发送给仪表盘 100MS
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 5,.mail_box_id = VCU_DATA_4,},//VCU_DATA_6, 发送给仪表盘 100MS
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 6,.mail_box_id = VCU_DATA_1,},//VCU_DATA_5, 发送给仪表盘 500MS
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 7,.mail_box_id = VCU_DATA_12,},//发送给BMS 1000MS
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 8,.mail_box_id = VCU_DATA_13,},//VCU_DATA_14 发送到GPS 3000MS
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 9,.mail_box_id = VCU_DATA_15,},//VCU_DATA_16 发送到GPS 3000MS
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 10,.mail_box_id = VCU_DATA_17,},//VCU_DATA_18 发送到GPS 3000MS
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 11,.mail_box_id = VCU_DATA_19,},//VCU_DATA_20 发送到GPS 3000MS
    {.mail_box_type = TX_MAILBOX_FILTER,.mail_box_number = 12,.mail_box_id = VCU_DATA_21,},//发送到GPS 3000MS

  },
  {
    /******************整车CAN接收邮箱**************** */
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 17,.mail_box_id = BMS_DATA_12,},//来自BMS 100MS 转发到MCU
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 18,.mail_box_id = DCDC_DATA_1,},//来自DC 500MS
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 19,.mail_box_id = BMS_DATA_1,.filter_mask = 0x9FF0FFFF},//BMS_DATA_3 来自BMS 100MS 转发到MCU
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 20,.mail_box_id = BMS_DATA_5,.filter_mask = 0x9FF0FFFF},//BMS_DATA_7 来自BMS 100MS 转发到MCU
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 21,.mail_box_id = BMS_DATA_8,.filter_mask = 0x9FF0FFFF},//BMS_DATA_9 来自BMS 100MS 转发到MCU
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 22,.mail_box_id = BMS_DATA_2,.filter_mask = 0x9FF0FFFF},//BMS_DATA_4 来自BMS 1000MS 转发到MCU
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 23,.mail_box_id = BMS_DATA_6,},//来自BMS 1000MS 转发到MCU
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 24,.mail_box_id = TMS_DATA_1,},//来自TMS 500MS 转发到BMS
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 25,.mail_box_id = BMS_DATA_10,},//来自BMS 500MS 转发到TMS
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 26,.mail_box_id = VCU_DATA_23,},//来自TMS 500MS
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 27,.mail_box_id = BMS_DATA_11,},//来自BMS 1000MS 转发到MCU
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 28,.mail_box_id = FIRE_DATA,},//灭火控制报文 1000MS
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 29,.mail_box_id = GPS_DATA_1,},//来自GPS 1000MS
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 30,.mail_box_id = GPS_DATA_2,},//来自GPS 1000MS
    {.mail_box_type = RX_MAILBOX_FILTER,.mail_box_number = 31,.mail_box_id = VEHICLE_VIN_DATA,},//来自上位机 可以分配到通用接收邮箱
    {.mail_box_type = RX_MAILBOX_ALL,.mail_box_number = 32,.mail_box_id = 0x00,},//通用接收邮箱
  },
};

static void setup_msg_obj_group(uint32_t can, MailBox_t *p_msg_obj);
CAN_MsgFrameType g_frame_type;

uint32_t g_cana_newdata_flag;//CANA邮箱接收到新数据标志位 一位代表一个邮箱 高16位为发送邮箱 低16位为接收邮箱
uint32_t g_canb_newdata_flag;//CANB邮箱接收到新数据标志位 一位代表一个邮箱 高16位为发送邮箱 低16位为接收邮箱


/** 
* @brief CANA GPIO 引脚配置
* @param void
* @note none
*/
void init_cana_gpio(void) {
  // Config the CANA_RX line  GPIO30
    GPIO_setPinConfig(CANA_RX_PIN);
    GPIO_setPadConfig(CANA_RX, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(CANA_RX, GPIO_QUAL_ASYNC);

  // Config the CANA_TX line  GPIO31
    GPIO_setPinConfig(CANA_TX_PIN);
    GPIO_setPadConfig(CANA_TX, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(CANA_TX, GPIO_QUAL_ASYNC);
}

/** 
* @brief CANB GPIO 引脚配置
* @param void
* @note none
*/
void init_canb_gpio(void) {
  // Config the CANB_RX line GPIO10
    GPIO_setPinConfig(CANB_RX_PIN);
    GPIO_setPadConfig(CANB_RX, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(CANB_RX, GPIO_QUAL_ASYNC);

  // Config the CANB_TX line GPIO6
    GPIO_setPinConfig(CANB_TX_PIN);
    GPIO_setPadConfig(CANB_TX, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(CANB_TX, GPIO_QUAL_ASYNC);
}

/** 
* @brief 初始化CANA模块函数
* @param void
* @note none 
*/
void init_power_can(void){
    CAN_initModule(POWER_CAN);

    CAN_setBitRate(POWER_CAN, DEVICE_SYSCLK_FREQ, BAUDRATE, BITTIME);
  // In the CAN_setBitRate function will call the CAN_setBitTiming at the end.

    // CAN_enableInterrupt(POWER_CAN, CAN_INT_ERROR | CAN_INT_STATUS | CAN_INT_IE0);

    // CAN_enableGlobalInterrupt(POWER_CAN, CAN_GLOBAL_INT_CANINT0);
	setup_msg_obj_group(POWER_CAN,&g_cana_mailboxes[0][0]);
    
  // Start CAN module operations

    CAN_startModule(POWER_CAN);
}

/** 
* @brief 初始化CANB模块函数
* @param void
* @note none
*/
void init_vehicle_can(void) {
    CAN_initModule(VEHICLE_CAN);

    CAN_setBitRate(VEHICLE_CAN, DEVICE_SYSCLK_FREQ, BAUDRATE, BITTIME);
  	// In the CAN_setBitRate function will call the CAN_setBitTiming at the end.

    // CAN_enableInterrupt(VEHICLE_CAN, CAN_INT_ERROR | CAN_INT_STATUS | CAN_INT_IE0);

    // CAN_enableGlobalInterrupt(VEHICLE_CAN, CAN_GLOBAL_INT_CANINT0);
	setup_msg_obj_group(VEHICLE_CAN,&g_canb_mailboxes[0][0]);

  	// Start CAN module operations
    CAN_startModule(VEHICLE_CAN);
}

/** 
* @brief 邮箱配置函数
* @param can CAN总线
* @param p_msg_obj_group 邮箱结构体指针
* @note //FIXME:目前看起来还是不利于阅读，进行优化跟拆解
*/
static void setup_msg_obj_group(uint32_t can, MailBox_t *p_msg_obj) {
  uint8_t i = 0;
  switch (can)
  {
  case POWER_CAN:{
            if(p_msg_obj->mail_box_type == TX_MAILBOX_ALL || p_msg_obj->mail_box_type == TX_MAILBOX_FILTER ){
                for (i = 1; i <= CANA_TX_MAILBOXES; i++) {
                  CAN_setupMessageObject(can, p_msg_obj->mail_box_number, p_msg_obj->mail_box_id, \
					CAN_MSG_FRAME_EXT, CAN_MSG_OBJ_TYPE_TX,0x00, 0x00 ,8);
				  p_msg_obj++;
                }
            }
            else if(p_msg_obj->mail_box_type == RX_MAILBOX_ALL || p_msg_obj->mail_box_type == RX_MAILBOX_FILTER ){
                for (i = 1; i <= CANA_RX_MAILBOXES; i++) {
					if (p_msg_obj->filter_mask != 0x00)
					{                  
						CAN_setupMessageObject(can, p_msg_obj->mail_box_number, p_msg_obj->mail_box_id,\
							 CAN_MSG_FRAME_EXT, CAN_MSG_OBJ_TYPE_RX,0x00, CAN_MSG_OBJ_USE_EXT_FILTER ,8);
					}
					else{
						CAN_setupMessageObject(can, p_msg_obj->mail_box_number, p_msg_obj->mail_box_id, \
							CAN_MSG_FRAME_EXT, CAN_MSG_OBJ_TYPE_RX,0x00, 0x00 ,8);
					}
					p_msg_obj++;
              }
            }
			else{
				p_msg_obj++;
			}
          }
    break;

  case VEHICLE_CAN:{
			if(p_msg_obj->mail_box_type == TX_MAILBOX_ALL || p_msg_obj->mail_box_type == TX_MAILBOX_FILTER ){
				for (i = 1; i <= CANB_TX_MAILBOXES; i++) {
                  CAN_setupMessageObject(can, p_msg_obj->mail_box_number, p_msg_obj->mail_box_id, \
					CAN_MSG_FRAME_EXT, CAN_MSG_OBJ_TYPE_TX,0x00, 0x00 ,8);
				  p_msg_obj++;
            	}
			}
			else if(p_msg_obj->mail_box_type == RX_MAILBOX_ALL || p_msg_obj->mail_box_type == RX_MAILBOX_FILTER ){
				for (i = 1; i <= CANB_RX_MAILBOXES; i++) {
					if (p_msg_obj->filter_mask != 0x00)
					{                  
						CAN_setupMessageObject(can, p_msg_obj->mail_box_number, p_msg_obj->mail_box_id, \
							CAN_MSG_FRAME_EXT, CAN_MSG_OBJ_TYPE_RX,0x00, CAN_MSG_OBJ_USE_EXT_FILTER ,8);
					}
					else{
						CAN_setupMessageObject(can, p_msg_obj->mail_box_number, p_msg_obj->mail_box_id,\
							 CAN_MSG_FRAME_EXT, CAN_MSG_OBJ_TYPE_RX,0x00, 0x00 ,8);
					}
					 p_msg_obj++;
				}
			}
			else{
				p_msg_obj++;
			}
          }
    break;
  }
}

/** 
* @brief CAN GPIO 初始化封装函数
* @param void
* @note none
*/
void config_can_gpio(void) {
    init_cana_gpio();
    init_canb_gpio();
}

/** 
* @brief CAN 外设初始化函数
* @param void
* @note none
*/
void init_can(void) {

    init_power_can();

    init_vehicle_can();
}

/** 
* @brief CAN外设中断配置函数
* @param void
* @note none
*/
void init_interrupt(void) {
  // Initialize PIE and clear PIE registers. Disables CPU interrupts.
    Interrupt_initModule();

  // Initialize the PIE vector table with pointers to the shell Interrupt
  // Service Routines (ISR).
    Interrupt_initVectorTable();

  // Enable Global Interrupt (INTM) and realtime interrupt (DBGM)
    EINT;
    ERTM;
  // Interrupts that are used in this example are re-mapped to
  // ISR functions found within this file.
  // This registers the interrupt handler in PIE vector table.
    Interrupt_register(INT_CANA0, &canaISR);
    // Interrupt_register(INT_CANB0, &canbISR);

  // Enable the CAN-A interrupt signal
    Interrupt_enable(INT_CANA0);
    // Interrupt_enable(INT_CANB0);
}

/** 
* @brief 发送消息复用邮箱时调用该函数
* @param void
* @note none
*/
void changing_msg_oject(uint32_t base, uint32_t objID, uint32_t msgID, uint8_t msgLen){
    ASSERT(CAN_isBaseValid(base));
    ASSERT((objID <= 32U) && (objID > 0U));
    ASSERT(msgLen <= 8U);

    //Read out the IFx Register sets
    // CAN_transferMessage(base,1,objID,0,0);
    HWREG_BP(base + CAN_O_IF1ARB) &= ~CAN_IF1ARB_ID_M;
    HWREG_BP(base + CAN_O_IF1ARB)  |= (msgID & CAN_IF1ARB_ID_M);
    HWREG_BP(base + CAN_O_IF1MCTL) &= ~CAN_IF1MCTL_DLC_M;
    HWREG_BP(base + CAN_O_IF1MCTL) |= (uint32_t)msgLen & CAN_IF1MCTL_DLC_M;
    //Write in the meesage to the RAM
    // CAN_transferMessage(base,1,objID,1,0);
    while(HWREG_BP(base + CAN_O_IF1CMD)&CAN_IF1CMD_BUSY == CAN_IF1CMD_BUSY){
    }
    HWREG_BP(base + CAN_O_IF1CMD) = ((uint32_t)0xB7 << 16) | (objID&0xFF);  
}

/** 
 * * @brief 硬件抽象层发送函数
 * * @param can	POWER_CAN / VEHICLE_CAN
 * * @param mailbox_sequnce 邮箱序号
 * * @param length 消息长度
 * * @param p_data 消息数据指针
 * * @return void
 * * @note 
 * */ 
void send_can_message(uint32_t can, uint32_t mailbox_sequnce, const uint16_t length, uint32_t* p_data){
    // uint8_t data[8] = {0};
    // uint64_to_uint8(p_data, data, 8);
    //CAN发送函数库函数自带32位发送处理
    CAN_sendMessage_32bit(can, mailbox_sequnce, length, p_data);
}

/** 
 * * @brief 硬件抽象层读取函数
 * * @param can	POWER_CAN / VEHICLE_CAN
 * * @param mailbox_sequnce 邮箱序号
 * * @param frame 消息帧格式 标准帧/扩展帧
 * * @param msg_id 消息id
 * * @param p_data 消息数据指针
 * * @return void
 * * @note 
 * */ 
void read_can_message(uint32_t can, uint32_t mailbox_sequnce, CAN_MsgFrameType frame, uint32_t msg_id, uint32_t *p_data){
    uint8_t data[8] = {0};
    //CAN接收函数
    CAN_readMessageWithID(can,mailbox_sequnce,&frame,&msg_id,data);
    uint8_to_uint64(data, p_data, 8);
}

/** 
 * * @brief 读取寄存器获取接收数据状态
 * * @param can CANA/CANB
 * * @return 获取的标志状态
 * * @note 如果数据接收成功会置1，读取状态之后读出对应邮箱的数据后会清零
 * */
uint32_t get_mailbox_newdata_flag(uint32_t can){
	uint32_t flags = 0;
	flags = HWREG_BP((can + CAN_O_NDAT_21));
	return flags;
}

/** 
 * * @brief 读取寄存器获取发送请求状态
 * * @param can CANA/CANB
 * * @return 获取的标志状态
 * * @note 
 * */
uint32_t get_mailbox_txpending_flag(uint32_t can){
	uint32_t flags = 0;
	flags = HWREG_BP((can + CAN_O_NDAT_21));
	return flags;
}
