cmake_minimum_required(VERSION 3.10)
project(LoggerTest)

set(CMAKE_CXX_STANDARD 11)

# 查找 spdlog 包
find_package(spdlog REQUIRED)

add_executable(logger_test
    ${CMAKE_CURRENT_SOURCE_DIR}/test_Mylogger.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Mylogger.cpp 
    ${CMAKE_CURRENT_SOURCE_DIR}/Configuration.cpp
)


target_link_libraries(logger_test
    PRIVATE
    spdlog::spdlog
    pthread
)
