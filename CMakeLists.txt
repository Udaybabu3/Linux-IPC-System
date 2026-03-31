cmake_minimum_required(VERSION 3.10)
project(linux-ipc-system)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Check for POSIX libraries (pthread, rt)
find_package(Threads REQUIRED)

add_compile_options(-Wall -Wextra -Werror)

include_directories(include)

# -------------------------------------------------------------
# Shared Memory App
# -------------------------------------------------------------
add_executable(shared_memory_app
    src/main_shared_memory.cpp
    src/shared_memory.cpp
    src/producer.cpp
    src/consumer.cpp
)
target_link_libraries(shared_memory_app Threads::Threads rt)

# -------------------------------------------------------------
# Message Queue App
# -------------------------------------------------------------
add_executable(message_queue_app
    src/main_message_queue.cpp
    src/message_queue.cpp
    src/producer.cpp
    src/consumer.cpp
)
target_link_libraries(message_queue_app Threads::Threads rt)

# -------------------------------------------------------------
# Benchmarks
# -------------------------------------------------------------
add_executable(benchmark
    benchmarks/benchmark.cpp
    src/shared_memory.cpp
    src/message_queue.cpp
    src/producer.cpp
    src/consumer.cpp
)
target_link_libraries(benchmark Threads::Threads rt)

# -------------------------------------------------------------
# Tests
# -------------------------------------------------------------
add_executable(stress_test
    tests/stress_test.cpp
    src/shared_memory.cpp
    src/message_queue.cpp
    src/producer.cpp
    src/consumer.cpp
)
target_link_libraries(stress_test Threads::Threads rt)
