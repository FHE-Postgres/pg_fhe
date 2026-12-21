cmake_minimum_required(VERSION 3.22)
project(fhe_client)

include(${CMAKE_CURRENT_SOURCE_DIR}/../cmake/FetchSEAL.cmake)

add_executable(encrypt src/encrypt.cpp)
add_executable(decrypt src/decrypt.cpp)
target_link_libraries(encrypt SEAL::seal)
target_link_libraries(decrypt SEAL::seal)
