cmake_minimum_required(VERSION 3.16)

set(PROJECT_NAME FlexRayTransmission)
project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${PROJECT_NAME}
  main.cpp
)

set(LIB_DIR ${CMAKE_SOURCE_DIR}/../../lib)
message(LIB_DIR ${LIB_DIR})
target_include_directories(${PROJECT_NAME} PRIVATE ${LIB_DIR}/headfiles)
message(INCLUDE_DIR ${LIB_DIR}/headfiles)
if(MSVC)
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/wizbus_lib.lib")
    message(LIB_DIR7777777777777 ${LIB_DIR})
else()
    target_link_libraries(${PROJECT_NAME} "${LIB_DIR}/libwizbus_lib.a")
endif()

# add_custom_command(
#   TARGET ${PROJECT_NAME}
#   POST_BUILD
#   COMMAND ${CMAKE_COMMAND} -E copy_if_different "${LIB_DIR}/libwizbus_lib.dll"
# "$<TARGET_FILE_DIR:${PROJECT_NAME}>")



