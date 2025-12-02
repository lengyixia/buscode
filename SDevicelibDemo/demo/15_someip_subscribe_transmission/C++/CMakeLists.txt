cmake_minimum_required(VERSION 3.16)

set(PROJECT_NAME 15_someip_subscribe_transmission)
project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${PROJECT_NAME}
  main.cpp
)
set(LIB_DIR ${CMAKE_SOURCE_DIR}/../../../SDK/Dll/)
#set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/../../../SDK/C++/)
set(INCLUDE_DIR "C:/Users/lai/Desktop/BusInsight_Pro/businsight4/SDeviceSomeip/public/")
target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDE_DIR})
set(LIB_DIR "C:/Users/lai/Desktop/BusInsight_Pro/make-out/Qt5.14.2x64/release/bin")
if(MSVC)
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/SDeviceSomeip.lib")
else()
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/SDeviceSomeip.dll")
endif()

#if(MSVC)
#    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/Dll_x64/SDeviceSomeip.lib")
#else()
#    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/Dll_x64/SDeviceSomeip.dll")
#endif()




