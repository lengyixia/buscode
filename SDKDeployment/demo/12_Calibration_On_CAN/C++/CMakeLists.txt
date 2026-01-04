cmake_minimum_required(VERSION 3.16)

set(PROJECT_NAME 12_Calibration_On_CAN)
project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${PROJECT_NAME}
  main.cpp
)

set(LIB_DIR ${CMAKE_SOURCE_DIR}/../../../SDK/Dll/)
set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/../../../SDK/C++/DeBusXcp)
target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDE_DIR})

if(MSVC)
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/Dll_x64/DeBusXcpLib.lib")
else()
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/Dll_x64/DeBusXcpLib.dll")
endif()

