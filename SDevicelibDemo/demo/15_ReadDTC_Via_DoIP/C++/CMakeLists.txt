cmake_minimum_required(VERSION 3.16)
message("CMake version: ${CMAKE_VERSION}")


set(PROJECT_NAME 15_ReadDTC_Via_DoIP)
project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
#set(LIB_DIR "C:/Users/lai/Desktop/BusInsight_Pro/make-out/Qt5.14.2x64/debug/bin")
set(LIB_DIR ${CMAKE_SOURCE_DIR}/../../../SDK/Dll/)
#set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${LIB_DIR}")

add_executable(${PROJECT_NAME}
  main.cpp
)



set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/../../../SDK/C++/)

target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDE_DIR})

if(MSVC)
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/SDeviceDoip.lib")
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/SDeviceLib.lib")
else()
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/SDeviceDoip.dll")
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/SDeviceLib.dll")
endif()



