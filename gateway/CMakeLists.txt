cmake_minimum_required(VERSION 3.16)

project(gateway LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# When configured with gateway/ as project root (standalone), add proto subdirectory
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    find_package(Protobuf REQUIRED)
    find_package(gRPC CONFIG REQUIRED)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../proto ${CMAKE_CURRENT_BINARY_DIR}/proto)
endif()

add_executable(gateway
    main.cpp
    GatewayImpl.cpp
    GatewayImpl.h
)

target_link_libraries(gateway
    PRIVATE
        project::chat_proto
)

target_include_directories(gateway
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

include(GNUInstallDirs)
install(TARGETS gateway
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
