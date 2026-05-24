cmake_minimum_required(VERSION 3.10)
project(student_manager)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加头文件目录
include_directories(${PROJECT_SOURCE_DIR}/include)

# 自动收集src目录下的而所有cpp文件
file(GLOB_RECURSE SRC_FILES ${PROJECT_SOURCE_DIR}/src/*.cpp)

# 生成可执行文件
add_executable(manager ${SRC_FILES})