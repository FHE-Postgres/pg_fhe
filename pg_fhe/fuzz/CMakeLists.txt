cmake_minimum_required(VERSION 3.22)
project(pg_fhe_fuzz)

if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR "libFuzzer needs clang: -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++")
endif()

set(SANITIZERS -fsanitize=address,undefined -fno-sanitize-recover=undefined)
add_compile_options(${SANITIZERS} -fsanitize=fuzzer-no-link -g)
add_link_options(${SANITIZERS})

include(${CMAKE_CURRENT_SOURCE_DIR}/../../cmake/FetchSEAL.cmake)

add_executable(fuzz_ckks_mult fuzz_ckks_mult.cpp ../src/ckks_ops.cpp)
target_include_directories(fuzz_ckks_mult PRIVATE ../src)
target_link_libraries(fuzz_ckks_mult SEAL::seal)
target_link_options(fuzz_ckks_mult PRIVATE -fsanitize=fuzzer)

add_executable(make_seeds make_seeds.cpp)
target_link_libraries(make_seeds SEAL::seal)
