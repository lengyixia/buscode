cmake_minimum_required(VERSION 3.5)

project(EcuSimulation LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 定义生成的库名称
add_library(EcuSimulation SHARED
    Ecu.cpp
    EcuSimulation.cpp
    TcpSocket.cpp
    UdpSocket.cpp

    Ecu.h
    EcuSimulation.h
    ReturnDefine.h
    TcpSocket.h
    UdpSocket.h
    EcuSimulation_global.h
)

target_include_directories(EcuSimulation PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(EcuSimulation PRIVATE ws2_32)

target_compile_definitions(EcuSimulation PRIVATE ECUSIMULATION_LIBRARY)

set_target_properties(EcuSimulation PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/../../../../EcuSimulation
)
