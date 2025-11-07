cmake_minimum_required(VERSION 3.16)

set(PROJECT_NAME doCan)
project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${PROJECT_NAME}
  main.cpp
)

set(LIB_DIR ${CMAKE_SOURCE_DIR}/../../lib)

target_include_directories(${PROJECT_NAME} PRIVATE ${LIB_DIR}/headfiles)

if(MSVC)
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/Dll_x64/wizbus_lib.lib")
else()
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/Dll_x64/libwizbus_lib.a")
endif()

# target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/Dll_x64/wizbus_lib.lib")
# target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/libwizbus_lib.a")


