#include "GatewayImpl.h"
#include <iostream>

GatewayImpl::GatewayImpl(const std::string_view gateway_listen_address, const std::string_view server_address) {
    m_gateway_address = gateway_listen_address;
    m_stub = chat::ChatService::NewStub(grpc::CreateChannel(std::string(server_address), grpc::InsecureChannelCredentials()));
}

GatewayImpl::~GatewayImpl() {
    if (m_server) {
        m_server->Shutdown();
        m_server->Wait();
    }
}

grpc::Status GatewayImpl::SendMessages(grpc::ServerContext *context, grpc::ServerReader<chat::TextMessage> *reader, chat::EmptyResponse *response) {
    // Create client context and writer for proxying to Server
    grpc::ClientContext client_context;
    chat::EmptyResponse server_response;
    
    // Create client writer for streaming messages to Server
    std::unique_ptr<grpc::ClientWriter<chat::TextMessage>> writer(m_stub->SendMessages(&client_context, &server_response));
    
    // Read messages from Client and forward them to Server
    chat::TextMessage msg;
    while (reader->Read(&msg)) {
        if (!writer->Write(msg)) {
            // Server closed the stream
            break;
        }
        std::cout << "Gateway: forwarded message from " << msg.sender() << " (" << msg.timestamp() << "): " << msg.text() << std::endl;
    }
    
    // Finish the client stream
    writer->WritesDone();
    grpc::Status status = writer->Finish();

    return status;
}

void GatewayImpl::Run() {
    grpc::ServerBuilder builder;
    builder.RegisterService(this);  // Register ourselves as a service
    builder.AddListeningPort(m_gateway_address, grpc::InsecureServerCredentials());
    m_server = builder.BuildAndStart();
    
    if (!m_server) {
        std::cerr << "Failed to start Gateway server" << std::endl;
        return;
    }
    
    std::cout << "Gateway listening on " << m_gateway_address << std::endl;
    m_server->Wait();
}
