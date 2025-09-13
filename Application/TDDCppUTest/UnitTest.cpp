#include "CppUTest/TestHarness.h"
#include "stdint.h"
extern "C" {
    #include "CAN_App.h" // 你的C头文件
    #include "DataProcessAPI.h"
    #include "MessageProcess.h"
    #include "Protocol.h"
}

//测试组函数
TEST_GROUP(DataProcessAPI)
{
    // 可选：在每个测试运行前设置 fixture
    void setup()
    {
        // 初始化工作，例如分配资源
    }

    // 可选：在每个测试运行后清理 fixture
    void teardown()
    {
        // 清理工作，例如释放资源
    }
};

//属于第一组的测试，第一个测试
TEST(DataProcessAPI, FirstTest)
{
   LONGS_EQUAL(8,get_value_bits(256)) ;
}

//属于第一组的测试，第二个测试
TEST(DataProcessAPI, SecondTest)
{
    LONGS_EQUAL(0xF0, generate_bit_mask(8,4));
}

