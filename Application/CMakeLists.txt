cmake_minimum_required(VERSION 3.10.0)

project(TDDCppUtest VERSION 0.1.0 LANGUAGES C CXX)

# 查找项目中的所有测试源文件
file(GLOB_RECURSE APP_SRC_DIR "C:/Users/10637/Desktop/Code_Repository/Application/TDDCppUTest/*.cpp")
# 查找 CppUTest 的源文件（路径根据你的实际结构调整）
file(GLOB_RECURSE CPPUTEST_SRC_LIST "C:/Program Files/cpputest-3.8/src/CppUTest/*.cpp" "C:/Program Files/cpputest-3.8/src/Platforms/C2000/*.cpp")

# 添加头文件包含目录
include_directories("C:/Program Files/cpputest-3.8/include")
include_directories("C:/Users/10637/Desktop/Code_Repository/Application/inc") # 如果测试文件需要包含项目头文件，可能需要添加 "../src"

add_executable(TDDCppUtest ${APP_SRC_DIR} ${CPPUTEST_SRC_LIST})

