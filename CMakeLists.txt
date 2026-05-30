cmake_minimum_required(VERSION 3.10)
project(student_manager VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

file(GLOB_RECURSE SRC_FILES ${PROJECT_SOURCE_DIR}/src/*.cpp)

add_executable(${PROJECT_NAME}_v${PROJECT_VERSION} ${SRC_FILES})

# 自动输出到 bin 文件夹
set_target_properties(${PROJECT_NAME}_v${PROJECT_VERSION}
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin
)