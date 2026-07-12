cmake_minimum_required(VERSION 3.16)

project(
    lperf
    VERSION 0.5.0
    DESCRIPTION "Linux Performance Toolkit (lperf)"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(
    lperf
    src/main.cpp
    src/cli/CommandParser.cpp
    src/cpu/CpuMonitor.cpp
    src/memory/MemoryMonitor.cpp
    src/disk/DiskMonitor.cpp
    src/common/PrintUtils.cpp
    src/common/Version.cpp
    src/common/Help.cpp
)

target_compile_options(lperf PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)
