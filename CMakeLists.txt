cmake_minimum_required(VERSION 3.16)

project(cpp-grpc-gateway LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cpp-grpc-gateway main.cpp)

include(GNUInstallDirs)
install(TARGETS cpp-grpc-gateway
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
add_subdirectory(gateway/gateway)
add_subdirectory(server/server)
add_subdirectory(client/client)
