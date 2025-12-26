cmake_minimum_required(VERSION 3.16)
project(untitled)

set(CMAKE_CXX_STANDARD 20)

add_executable(untitled main.cpp)

# Link MySQL Connector/C++ with full path
target_link_libraries(untitled
    /usr/lib/x86_64-linux-gnu/libmysqlcppconn.so
    pthread
)
