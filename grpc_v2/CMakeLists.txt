cmake_minimum_required(VERSION 3.15)
project(grpc_demo)

set(CMAKE_CXX_STANDARD 17)

find_package(Protobuf REQUIRED)
find_package(gRPC REQUIRED)

include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/proto
)

add_executable(server
    server/server.cpp
    proto/order.pb.cc
    proto/order.grpc.pb.cc
)

target_link_libraries(server
    gRPC::grpc++
    protobuf::libprotobuf
)

add_executable(client
    client/client.cpp
    proto/order.pb.cc
    proto/order.grpc.pb.cc
)

target_link_libraries(client
    gRPC::grpc++
    protobuf::libprotobuf
)
