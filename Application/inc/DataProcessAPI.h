/** 
 * * @file DataProcessAPI.h 
 * * @brief 对于抽象64位数据结构处理的API，由于在应用层协议中，将8字节的CAN数据域进行以比特位划分的，同时还包含了一些DSP数据处理API 
 * * @author JetzeyChen 
 * * @date 创建日期 2025/9/9
 * */

 #ifndef    __DATAPROCESSAPI_H__
 #define    __DATAPROCESSAPI_H__

#include "CAN_App.h"

#define LSB 0U //最低有效位
#define DOUBLE_WORD_MSB 63 //双字最大有效位
#define WORD_MSB 31U // 字最大有效位
#define DOUBLE_BYTE_MSB 15U //双字节最大有效位
#define BYTE_MSB 7U //字节最大有效位

#define CLEAR_ALL_VALUE(x) clear_value_2_target(0,64,x)

typedef enum{
    PART1, //uint64结构中的第一个uin32数据内容
    PART2, //uint64结构中的第二个uin32数据内容
    CROSS,//uint64结构中跨越二个uin32的数据内容
}DATA_PART;

//数据处理层
typedef enum{
	DIGITAL_DATA,//数值数据
	SWITCH_SIGNAL,//开关信号
	ENCODE_DATA,//编码信号
}DataUnitType;

typedef struct{
	char* string_id;
	DataUnitType data_unit_type;//数据单元类型
	uint8_t start_bit;//起始位
	uint8_t bits;//位长度
	int32_t offset;//偏移量
	float zoom_factor;//缩放因子/分辨率
}DataUnitStruct;//数据单元是消息数据结构的基本单元


static void little_endian_2_big_endian(uint8_t *p_data,uint8_t data_len);
inline uint32_t generate_bit_mask(uint8_t start_bit, uint8_t len);
void inline uin32_to_uint8(uint32_t* p_source_data, uint8_t* p_destination_data, uint8_t bytes);
void inline uint8_to_uint32(uint8_t* sourceData, uint32_t* destinationData,uint8_t bytes);
inline DATA_PART IsPart1or2(uint8_t start_bit,uint8_t len);
inline void split_data_into_2part(uint8_t start_bit,uint8_t len,uint32_t *p_value ,uint32_t *p_part1,uint8_t* p_part1_len,uint32_t *p_part2,uint8_t* p_part2_len);
inline void set_part1_data(uint8_t start_bit,uint8_t bits, uint32_t *p_value,uint32_t *p_target);
inline void set_part2_data(uint8_t start_bit,uint8_t bits, uint32_t *p_value,uint32_t *p_target);
inline void set_cross_data(uint8_t start_bit,uint8_t bits, uint32_t *p_value,uint32_t *p_target);
static inline uint32_t get_part1_data(uint8_t start_bit,uint8_t bits, uint32_t *p_target);
inline uint32_t get_part2_data(uint8_t start_bit,uint8_t bits, uint32_t *p_target);
inline uint32_t get_cross_data(uint8_t start_bit,uint8_t bits, uint32_t *p_target);
uint32_t get_vlaue_from_target(uint8_t start_bit,uint8_t bits,uint32_t *p_target);

inline uint8_t get_value_bits(uint32_t value);
inline void check_overflow(uint8_t start_bit,uint8_t len);
void uint64_to_uint8(uint32_t *p_source_data , uint8_t* p_destination_data, uint8_t bytes);
void uint8_to_uint64(uint8_t* p_source_data ,uint32_t* p_destination_data, uint8_t bytes);
void set_vlaue_2_target(uint8_t start_bit,uint8_t bits, uint32_t p_value,uint32_t *p_target);
void clear_value_2_target(uint8_t start_bit,uint8_t bits, uint32_t *p_target);
uint32_t get_vlaue_from_target(uint8_t start_bit,uint8_t bits,uint32_t *p_target);

 #endif
