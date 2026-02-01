#include "ServerImpl.h"
#include <iostream>

ServerImpl::ServerImpl(const std::string_view server_address) {
    m_server_address = server_address;
}

ServerImpl::~ServerImpl() {
    if (m_server) {
        m_server->Shutdown();
        m_server->Wait();
    }
}

void ServerImpl::Run() {
    grpc::ServerBuilder builder;
    builder.RegisterService(this);  // Register ourselves as a service
    builder.AddListeningPort(m_server_address, grpc::InsecureServerCredentials());
    m_server = builder.BuildAndStart();

    if (!m_server) {
        std::cerr << "Failed to start server" << std::endl;
        return;
    }

    std::cout << "Server listening on " << m_server_address << std::endl;
    m_server->Wait();
}

grpc::Status ServerImpl::SendMessages(grpc::ServerContext *context, grpc::ServerReader<chat::TextMessage> *reader, chat::EmptyResponse *response) {
    chat::TextMessage msg;
    
    // Read messages from the stream (from Gateway)
    while (reader->Read(&msg)) {
        std::cout << "Received message from " << msg.sender() 
                  << " at " << msg.timestamp() 
                  << ": " << msg.text() << std::endl;
    }
    
    // Check if the stream ended normally or with an error
    if (context->IsCancelled()) {
        return grpc::Status(grpc::StatusCode::CANCELLED, "Client cancelled the request");
    }

    return grpc::Status::OK;
}
