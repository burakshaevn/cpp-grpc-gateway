cmake_minimum_required(VERSION 3.16)

project(proto LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Protobuf REQUIRED)
find_package(gRPC CONFIG REQUIRED)

set(PROTO_FILE "${CMAKE_CURRENT_SOURCE_DIR}/chat.proto")

# Location of the generated files
set(GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}")


add_library(chat_proto STATIC)

get_target_property(GRPC_CPP_PLUGIN_EXECUTABLE gRPC::grpc_cpp_plugin LOCATION)

# Generate protobuf-files (.pb.cc and .pb.h)
protobuf_generate(
    TARGET chat_proto
    LANGUAGE cpp
    PROTOC_OUT_DIR ${GENERATED_DIR}
    PROTOS ${PROTO_FILE}
)

# Generate gRPC-files (.grpc.pb.cc and .grpc.pb.h)
protobuf_generate(
    TARGET chat_proto
    LANGUAGE grpc
    GENERATE_EXTENSIONS .grpc.pb.cc .grpc.pb.h
    PLUGIN "protoc-gen-grpc=${GRPC_CPP_PLUGIN_EXECUTABLE}"
    PROTOC_OUT_DIR ${GENERATED_DIR}
    PROTOS ${PROTO_FILE}
)

target_link_libraries(chat_proto PUBLIC
    protobuf::libprotobuf
    gRPC::grpc++
)
target_include_directories(chat_proto PUBLIC
    ${GENERATED_DIR}
)

add_library(project::chat_proto ALIAS chat_proto)
