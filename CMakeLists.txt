cmake_minimum_required(VERSION 3.16)

project(cpp-grpc-gateway LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Protobuf REQUIRED)
find_package(gRPC CONFIG REQUIRED)

add_subdirectory(proto)
add_subdirectory(gateway)
add_subdirectory(server)
add_subdirectory(client)

# Launcher: runs server, gateway, client in separate console windows
add_executable(cpp-grpc-gateway main.cpp)
target_link_libraries(cpp-grpc-gateway PRIVATE)
add_dependencies(cpp-grpc-gateway server gateway client)
