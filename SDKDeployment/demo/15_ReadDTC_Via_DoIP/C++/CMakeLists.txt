cmake_minimum_required(VERSION 3.16)
message("CMake version: ${CMAKE_VERSION}")


set(PROJECT_NAME 15_ReadDTC_Via_DoIP)
project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(LIB_DIR ${CMAKE_SOURCE_DIR}/../../../SDK/Dll/)
#set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${LIB_DIR}")

add_executable(${PROJECT_NAME}
  main.cpp
)



set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/../../../SDK/C++/DeBusDoip)
target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDE_DIR})
set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/../../../SDK/C++/DeBusComLib)
target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDE_DIR})

if(MSVC)
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/Dll_x64/DeBusDoip.lib")
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/Dll_x64/DeBusComLib.lib")
else()
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/Dll_x64/DeBusDoip.dll")
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/Dll_x64/DeBusComLib.dll")
endif()



