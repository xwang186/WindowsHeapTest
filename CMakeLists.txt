cmake_minimum_required(VERSION 4.1)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(heaptest)
# Define executable
include_directories(${CMAKE_SOURCE_DIR}/include)
add_executable(alloc_benchmark src/alloc_common.cpp src/main.cpp)
add_executable(alloc_benchmark_multi src/alloc_common.cpp src/multi_thread_main.cpp)


find_package(Threads REQUIRED)
target_link_libraries(alloc_benchmark_multi PRIVATE Threads::Threads)

include(CTest)
if(BUILD_TESTING)
    add_test(NAME count_threads COMMAND alloc_benchmark_multi --threads 3 --iterations 17)
    set_tests_properties(count_threads PROPERTIES PASS_REGULAR_EXPRESSION "Total allocations: 51[\r\n]")
    add_test(NAME count_one COMMAND alloc_benchmark_multi -t 1 --iterations 16)
    set_tests_properties(count_one PROPERTIES PASS_REGULAR_EXPRESSION "Total allocations: 16[\r\n]")
    foreach(arg IN ITEMS 0 -1 bad 2x)
        add_test(NAME reject_threads_${arg} COMMAND alloc_benchmark_multi -t ${arg} --iterations 1)
        set_tests_properties(reject_threads_${arg} PROPERTIES WILL_FAIL TRUE)
    endforeach()
    add_test(NAME reject_iterations COMMAND alloc_benchmark_multi --iterations 0)
    set_tests_properties(reject_iterations PROPERTIES WILL_FAIL TRUE)
endif()
