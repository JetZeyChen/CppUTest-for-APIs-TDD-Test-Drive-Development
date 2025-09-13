#include "DataProcessAPI.h"

/** 
 * * @brief 小端序转换位大端序的函数
 * * @param p_data 需要转换的数据的指针
 * * @param data_len 需要转换的数据长度/字节数
 * * @return void 
 * * @note None
 * */
static void little_endian_2_big_endian(uint8_t *p_data,uint8_t data_len){ 
    uint8_t i;
    uint32_t temp = 0;
    uint8_t* p_temp;
    p_temp = p_data + data_len - 1;//point to the end of data

    for(i = 0; i < (data_len/2); i++)
    {
        if(p_data == p_temp)//poin to the same data unit
            break;
        //exchang the data
        temp = *p_data;
        *p_data = *p_temp;
        *p_temp = *p_data;
        //point to the next pair of data uints 
        p_data++;
        p_temp--;
    }
}

/** 
 * * @brief 获取一个数值所占比特位 
 * * @param value 获取的数值
 * * @return 返回的是该数值的比特位数 
 * * @note None 
 * */
inline uint8_t get_value_bits(uint32_t value){
    uint8_t n = 1;
    while(value > 0)//calculate how many bits the *value has
    {
        value >>= 1;
        n++;
    }
    return n;
}

/** 
 * * @brief 生成一个位掩码，用于后续数据位处理 
 * * @param start_bit 掩码的起始位
 * * @param len 掩码的长度 
 * * @return 返回该位掩码 
 * * @note None
 * */
static inline uint32_t generate_bit_mask(uint8_t start_bit, uint8_t len){
    uint8_t i = 0;
    uint32_t mask = 0x1;
    for(i = 0;i < len - 1; i++){//generate the bits mask
        mask <<= 1;
        mask += 0x1;
    }
    mask <<= start_bit;
    return mask;
}

/** 
 * * @brief 将uint32数据转换为uint8数据 
 * * @param p_source_data uint32的源数据地址
 * * @param p_destination_data uint8的目的地址
 * * @param bytes 转换的字节数量 1-4
 * * @return void 
 * * @note None
 * */
static void inline uin32_to_uint8(uint32_t* p_source_data, uint8_t* p_destination_data, uint8_t bytes){
    uint32_t mask;
    uint32_t temp;
    uint8_t i;
    mask = generate_bit_mask(0, 8);
    temp = *p_source_data;
    for(i = 0;i < bytes; i++)
    {
        *p_destination_data =(uint8_t) (temp & mask);
        temp >>= 8;
        p_destination_data++;
    }
}

/** 
 * * @brief 将uint8数据转换为uint32数据 
 * * @param p_source_data uint8的源数据地址
 * * @param p_destination_data uint32的目的地址
 * * @param bytes 转换的字节数量 1-4
 * * @return void 
 * * @note None
 * */
static void inline uint8_to_uint32(uint8_t* sourceData, uint32_t* destinationData,uint8_t bytes){
    uint32_t temp = 0;
    uint8_t i = 0;
    for(i = 0;i < bytes; i++){
        temp = *sourceData;
        temp <<= 8;
        sourceData++;
    }
    *destinationData = temp;
}

/** 
 * * @brief 将抽象数据结构uint64转换成uint8
 * * @param p_source_data 需要转换的uint64源数据的地址
 * * @param p_destination_data 需要转换的uint8目的地址
 * * @param bytes 需要转换的字节数
 * * @return void 
 * * @note 这里可能就涉及到大小端序的问题，目前未进行处理
 * */
void uint64_to_uint8(uint32_t *p_source_data , uint8_t* p_destination_data, uint8_t bytes){
    if(bytes < 5)
        uin32_to_uint8(p_source_data,p_destination_data,bytes);
    else{
        uin32_to_uint8(p_source_data,p_destination_data,4);
        uin32_to_uint8(p_source_data+1,p_destination_data,bytes - 4);
    }
}

/** 
 * * @brief 将uint8转换成抽象数据结构uint64
 * * @param p_source_data 需要转换的uint8源数据的地址
 * * @param p_destination_data 需要转换的uint64目的地址
 * * @param bytes 需要转换的字节数
 * * @return void 
 * * @note 这里可能就涉及到大小端序的问题，目前未进行处理
 * */
void uint8_to_uint64(uint8_t* p_source_data ,uint32_t* p_destination_data, uint8_t bytes){

    /*方法1*/
    // uint8_t i = 0;
    // for ( i = 0; i < bytes; i++)
    // {
    //     if(i == 4){
    //         p_destination_data++;
    //     }
    //     *p_destination_data = *p_source_data;
    //     p_source_data++;
    // }
    /*方法2*/
    uint8_to_uint32(p_source_data, p_destination_data, bytes / 2);
    uint8_to_uint32(p_source_data, p_destination_data++, bytes / 2);
}

/** 
 * * @brief 检验输入数据是否溢出的ASSERT()宏函数的封装函数
 * * @param start_bit 输入的数据起始位
 * * @param len 输入的数据长度 
 * * @return void 
 * * @note None
 * */
inline void check_overflow(uint8_t start_bit,uint8_t len){
     ASSERT(start_bit <= DOUBLE_WORD_MSB);
     ASSERT(start_bit + len -1 <= DOUBLE_WORD_MSB);
}


/** 
 * * @brief 判断一个数据其在两个uint32位的数据构成的64位抽象数据结构中的位置
 * * @param start_bit 数据的起始位
 * * @param len 数据的位长度/位数
 * * @return 返回该数据是在PART1：第一个uint32，还是PART2：第二uint32，或是CROSS：跨越两个uint32 
 * * @note None
 * */
static inline DATA_PART IsPart1or2(uint8_t start_bit,uint8_t len){
    if(start_bit < 31)
        if(start_bit + len - 1 > 31)
            return CROSS;
        else
            return PART1;
    else
        return PART2;
}

/** 
 * * @brief 将一个跨越两个32位数据格式的数值拆分为两个部分 
 * * @param start_bit 数值的起始位
 * * @param len 数值的位长度
 * * @param p_value 数值的指针 
 * * @param p_part1 需要输出的第一部分数据的指针
 * * @param p_part1_len 需要输出的第一部分数据长度的指针
 * * @param p_part2 需要输出的第二部分数据的指针
 * * @param p_part2_len 需要输出的第二部分数据长度的指针    
 * * @return void 
 * * @note None
 * */
static inline void split_data_into_2part(uint8_t start_bit,uint8_t len,uint32_t *p_value ,uint32_t *p_part1,uint8_t* p_part1_len,uint32_t *p_part2,uint8_t* p_part2_len){
    uint32_t mask = 0;
    *p_part1_len = WORD_MSB - start_bit + 1;
    *p_part2_len = len - *p_part1_len;
    mask = generate_bit_mask(0, *p_part1_len);
    *p_part1 = *p_value & mask;
    *p_part2 = *p_value >> *p_part1_len; 
}



/*************************设置数据内容函数******************************** */
/** 
 * * @brief 设置位于第一个uint32格式的数值 
 * * @param start_bit 数值的起始位
 * * @param bits 数值的位数
 * * @param p_value 数值的指针 
 * * @param p_target 需要设置的目标的指针
 * * @return void 
 * * @note None
 * */
static inline void set_part1_data(uint8_t start_bit,uint8_t bits, uint32_t *p_value,uint32_t *p_target){
    uint32_t mask = 0;
    uint32_t temp = 0;
    mask = generate_bit_mask(start_bit, bits);
    mask <<= start_bit;
    *p_target &= ~mask;//clear the last value
    temp = *p_value << start_bit;
    *p_target |= temp; //set the new vlaue
}

/** 
 * * @brief 设置位于第二个uint32格式的数值 
 * * @param start_bit 数值的起始位
 * * @param bits 数值的位数
 * * @param p_value 数值的指针 
 * * @param p_target 需要设置的目标的指针
 * * @return void 
 * * @note None
 * */
static inline void set_part2_data(uint8_t start_bit,uint8_t bits, uint32_t *p_value,uint32_t *p_target){
    uint32_t temp;
    uint32_t mask = 0;
    p_target++;
    start_bit %= 32;
    mask = generate_bit_mask(start_bit, bits);
    mask <<= start_bit;
    *p_target &= ~mask;//clear the last value
    temp = *p_value << start_bit;
    *p_target |= temp; //set the new vlaue
}

/** 
 * * @brief 设置跨越二个uint32格式的数值 
 * * @param start_bit 数值的起始位
 * * @param bits 数值的位数
 * * @param p_value 数值的指针 
 * * @param p_target 需要设置的目标的指针
 * * @return void 
 * * @note 由于跨越两个uint32格式，但是两个uint32是逻辑与物理上是连续的
 * */
static inline void set_cross_data(uint8_t start_bit,uint8_t bits, uint32_t *p_value,uint32_t *p_target){
    uint8_t Part1len = 0;
    uint8_t Part2len = 0;
    uint32_t Part1Value = 0,Part2Value = 0;
    split_data_into_2part(start_bit, bits, p_value, &Part1Value,&Part1len, &Part2Value,&Part2len);
    set_part1_data(start_bit, Part1len, &Part1Value, p_target);
    set_part2_data(0, Part2len, &Part2Value, p_target);
}

/** 
 * * @brief 设置数值到目标对象,是对三种情况赋值函数的一个封装 
 * * @param start_bit 数值的起始位
 * * @param bits 数值的位数
 * * @param p_value 数值
 * * @param p_target 需要设置的目标的指针
 * * @return void 
 * * @note 设置目标对象是64位的抽象数据结构
 * */
void set_vlaue_2_target(uint8_t start_bit,uint8_t bits, uint32_t p_value,uint32_t *p_target){
    DATA_PART state;
    state = IsPart1or2(start_bit,bits);
    switch (state) {
        case PART1:
                    set_part1_data(start_bit,bits, &p_value, p_target);
                    break;
        case PART2:
                    set_part2_data(start_bit,bits, &p_value, p_target);
                    break;
        case CROSS:
                    set_cross_data(start_bit,bits, &p_value, p_target);
                    break;
    }
}

/** 
 * * @brief 清除数据函数，本质上是调用赋值函数对目标赋值为0
 * * @param start_bit 数值的起始位
 * * @param bits 数值的位数
 * * @param p_target 需要设置的目标的指针
 * * @return void 
 * * @note 设置目标对象是64位的抽象数据结构
 * */
void clear_value_2_target(uint8_t start_bit,uint8_t bits, uint32_t *p_target){
    set_vlaue_2_target(start_bit, bits,0x0000,p_target);
}
/************************************************************************** */

/**********************获取数据内容函数************************************* */
/** 
 * * @brief 获取位于第一个uint32格式的数值 
 * * @param start_bit 数值的起始位
 * * @param bits 数值的位数
 * * @param p_value 数值的指针 
 * * @param p_target 需要获取的目标的指针
 * * @return 获取的数值 
 * * @note None
 * */
static inline uint32_t get_part1_data(uint8_t start_bit,uint8_t bits, uint32_t *p_target){
    uint32_t mask = 0;
    uint32_t temp = 0;
    mask = generate_bit_mask(start_bit, bits);
    mask <<= start_bit;
    temp =  *p_target & mask;//fetch the value
    temp >>= start_bit;//shift to right
    return temp;
}

/** 
 * * @brief 获取位于第二个uint32格式的数值 
 * * @param start_bit 数值的起始位
 * * @param bits 数值的位数
 * * @param p_value 数值的指针 
 * * @param p_target 需要获取的目标的指针
 * * @return 获取的数值
 * * @note None
 * */
static inline uint32_t get_part2_data(uint8_t start_bit,uint8_t bits, uint32_t *p_target){
    uint32_t temp;
    uint32_t mask = 0;
    p_target++;
    start_bit %= 32;
    mask = generate_bit_mask(start_bit, bits);
    mask <<= start_bit;
    temp = *p_target & mask;//fetch the last value
    temp >>= start_bit;
    return temp;
}

/** 
 * * @brief 获取跨越二个uint32格式的数值 
 * * @param start_bit 数值的起始位
 * * @param bits 数值的位数
 * * @param p_value 数值的指针 
 * * @param p_target 需要获取的目标的指针
 * * @return void 
 * * @note 由于跨越两个uint32格式，但是两个uint32是逻辑与物理上是连续的
 * */
static inline uint32_t get_cross_data(uint8_t start_bit,uint8_t bits, uint32_t *p_target){
    uint8_t part1_len = 0;
    uint8_t part2_len = 0;
    uint32_t part1_value = 0,part2_value = 0, temp = 0;
    uint32_t mask = 0;

    mask = generate_bit_mask(0,bits);
    split_data_into_2part(start_bit, bits, &mask, NULL, &part1_len, NULL, &part2_len);
    part1_value = get_part1_data(start_bit, part1_len, p_target);
    part2_value = get_part2_data(0, part2_len, p_target);
    temp = (part1_value << part2_len) | part2_value;
    return temp;
}

/** 
 * * @brief 从目标对象获取数值,是对三种情况获取函数的一个封装 
 * * @param start_bit 数值的起始位
 * * @param bits 数值的位数 
 * * @param p_target 需要获取的目标的指针
 * * @return 获取的数值 
 * * @note 设置目标对象是64位的抽象数据结构
 * */
uint32_t get_vlaue_from_target(uint8_t start_bit,uint8_t bits,uint32_t *p_target){
    DATA_PART state;
    uint32_t temp = 0;
    state = IsPart1or2(start_bit,bits);
    switch (state) {
        case PART1:
                    temp = get_part1_data(start_bit,bits, p_target);
                    break;
        case PART2:
                    temp = get_part2_data(start_bit,bits, p_target);
                    break;
        case CROSS:
                    temp = get_cross_data(start_bit,bits, p_target);
                    break;
    }
    return temp;
}
/************************************************************************* */

/********************************DSP API********************************** */
/** 
 * * @brief 取均值滤波函数
 * * @param 参数1 参数1说明 
 * * @param 参数2 参数2说明 
 * * @return 返回值说明 
 * * @note 注意事项（可选） 
 * */

/** 
 * * @brief 滑动窗口滤波函数
 * * @param 参数1 参数1说明 
 * * @param 参数2 参数2说明 
 * * @return 返回值说明 
 * * @note 注意事项（可选） 
 * */


/** 
 * * @brief 线性回归函数
 * * @param 参数1 参数1说明 
 * * @param 参数2 参数2说明 
 * * @return 返回值说明 
 * * @note 注意事项（可选） 
 * */


/** 
 * * @brief 卡尔曼滤波函数
 * * @param 参数1 参数1说明 
 * * @param 参数2 参数2说明 
 * * @return 返回值说明 
 * * @note 注意事项（可选） 
 * */


/************************************************************************* */

/********************************MATH API********************************** */
/** 
 * * @brief 数学求平方函数
 * * @param 参数1 参数1说明 
 * * @param 参数2 参数2说明 
 * * @return 返回值说明 
 * * @note 注意事项（可选） 
 * */

 /** 
 * * @brief 数学求平方根运算
 * * @param 参数1 参数1说明 
 * * @param 参数2 参数2说明 
 * * @return 返回值说明 
 * * @note 注意事项（可选） 
 * */

 /** 
 * * @brief 数学取对数运算函数
 * * @param 参数1 参数1说明 
 * * @param 参数2 参数2说明 
 * * @return 返回值说明 
 * * @note 注意事项（可选） 
 * */


/** 
 * * @brief 数学求两点距离运算
 * * @param 参数1 参数1说明 
 * * @param 参数2 参数2说明 
 * * @return 返回值说明 
 * * @note 注意事项（可选） 
 * */



/** 
 * * @brief 数学角度°转弧度rad
 * * @param 参数1 参数1说明 
 * * @param 参数2 参数2说明 
 * * @return 返回值说明 
 * * @note 注意事项（可选） 
 * */


 /** 
 * * @brief 数学弧度rad转角度°
 * * @param 参数1 参数1说明 
 * * @param 参数2 参数2说明 
 * * @return 返回值说明 
 * * @note 注意事项（可选） 
 * */


/** 
 * * @brief 数学转速rpm转角速度rad/s
 * * @param 参数1 参数1说明 
 * * @param 参数2 参数2说明 
 * * @return 返回值说明 
 * * @note 注意事项（可选） 
 * */


/** 
 * * @brief 数学角速度rad/s转转速rpm
 * * @param 参数1 参数1说明 
 * * @param 参数2 参数2说明 
 * * @return 返回值说明 
 * * @note 注意事项（可选） 
 * */
/************************************************************************** */
