cmake_minimum_required(VERSION 3.5)

project(EcuSimulation LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt 配置
find_package(Qt5 COMPONENTS Core Network REQUIRED)
# 定义生成的库名称
add_library(EcuSimulation SHARED
    Ecu.cpp
    EcuSimulation.cpp
    TcpClient.cpp
    utility/lasaLog.cpp

    Ecu.h
    EcuSimulation.h
    ReturnDefine.h
    TcpClient.h
    utility/lasaLog.h
    EcuSimulation_global.h
)

target_include_directories(EcuSimulation PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
    ${PROJECT_SOURCE_DIR}/utility
)

target_link_libraries(EcuSimulation PRIVATE Qt5::Core Qt5::Network ws2_32)

target_compile_definitions(EcuSimulation PRIVATE ECUSIMULATION_LIBRARY)

