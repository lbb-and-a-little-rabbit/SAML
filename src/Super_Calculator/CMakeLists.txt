cmake_minimum_required(VERSION 3.26)
project(Super_Calculator)
set(CMAKE_CXX_STANDARD 20)

file(GLOB SRC_LIST ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

add_library(calc_static STATIC ${SRC_LIST})
add_library(calc_shared SHARED ${SRC_LIST})

set_target_properties(calc_static PROPERTIES 
    OUTPUT_NAME calc
    ARCHIVE_OUTPUT_DIRECTORY ${STATIC_LIB_PATH}
)

set_target_properties(calc_shared PROPERTIES
    OUTPUT_NAME calc
    RUNTIME_OUTPUT_DIRECTORY ${SHARED_LIB_PATH}   
    ARCHIVE_OUTPUT_DIRECTORY ${STATIC_LIB_PATH}   
)


target_include_directories(calc_static PUBLIC ${INCLUDE_PATH})
target_include_directories(calc_shared PUBLIC ${INCLUDE_PATH})