cmake_minimum_required(VERSION 3.22)
project(pg_fhe)

set(CMAKE_C_STANDARD 99)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include(${CMAKE_CURRENT_SOURCE_DIR}/../cmake/FetchSEAL.cmake)

find_program(PG_CONFIG pg_config)
if(NOT PG_CONFIG)
    message(FATAL_ERROR "pg_config not found")
endif()
execute_process(COMMAND ${PG_CONFIG} --includedir-server
                OUTPUT_VARIABLE PG_INCLUDEDIR_SERVER
                OUTPUT_STRIP_TRAILING_WHITESPACE)

add_library(pg_fhe MODULE src/pg_fhe.cpp src/ckks_ops.cpp)
target_include_directories(pg_fhe PRIVATE ${PG_INCLUDEDIR_SERVER})
target_link_libraries(pg_fhe SEAL::seal)
set_target_properties(pg_fhe PROPERTIES PREFIX "")
