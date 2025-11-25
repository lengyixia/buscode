cmake_minimum_required(VERSION 3.16)

set(PROJECT_NAME 12_Calibration_On_CAN)
project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

 set(LIB_DIR ${CMAKE_SOURCE_DIR}/../../../XCP_SDK)
 set(DEBUG_DIR ${LIB_DIR}/x64)
 set(RELEASE_DIR ${LIB_DIR}/x64)
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${RELEASE_DIR})
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${DEBUG_DIR})
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${RELEASE_DIR})

add_executable(${PROJECT_NAME}
  main.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE ${LIB_DIR}/head)

if(MSVC)
    target_link_libraries(${PROJECT_NAME}
        $<$<CONFIG:Debug>:${DEBUG_DIR}/SDevXcpLib.lib>
        $<$<CONFIG:Release>:${RELEASE_DIR}/SDevXcpLib.lib>
        )
else()
    target_link_libraries(${PROJECT_NAME}
        $<$<CONFIG:Debug>:${DEBUG_DIR}/SDevXcpLib.dll>
        $<$<CONFIG:Release>:${RELEASE_DIR}/SDevXcpLib.dll>
        )
endif()




