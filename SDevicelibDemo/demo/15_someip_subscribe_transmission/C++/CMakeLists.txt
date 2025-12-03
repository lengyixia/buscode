cmake_minimum_required(VERSION 3.16)

set(PROJECT_NAME 15_someip_subscribe_transmission)
project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(LIB_DIR "C:/Users/lai/Desktop/BusInsight_Pro/make-out/Qt5.14.2x64/release/bin")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${LIB_DIR}")
message(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")

add_executable(${PROJECT_NAME}
  main.cpp
)

set(INCLUDE_DIR "C:/Users/lai/Desktop/BusInsight_Pro/businsight4/SDeviceSomeip/public/")
target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDE_DIR})


if(MSVC)
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/SDeviceSomeip.lib")
else()
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/SDeviceSomeip.dll")
endif()





