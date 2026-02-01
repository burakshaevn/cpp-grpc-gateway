#include "ClientImpl.h"
#include <iostream>
#include <string>
#include <chrono>
#include <fstream>
#include <exception>
#include <ctime>
#include <iomanip>

namespace {
void g_logExceptionToFile(const std::exception& e, const std::string& context = "") {
    std::ofstream log_file("client_errors.log", std::ios::app);
    if (log_file.is_open()) {
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                      now.time_since_epoch()) % 1000;

        log_file << "[" << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S")
                 << "." << std::setfill('0') << std::setw(3) << ms.count() << "] ";

        if (!context.empty()) {
            log_file << "[" << context << "] ";
        }

        log_file << "Exception: " << e.what() << std::endl;
        log_file.close();
    }
}

void g_logErrorToFile(const std::string& error, const std::string& context = "") {
    std::ofstream log_file("client_errors.log", std::ios::app);
    if (log_file.is_open()) {
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                      now.time_since_epoch()) % 1000;

        log_file << "[" << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S")
                 << "." << std::setfill('0') << std::setw(3) << ms.count() << "] ";

        if (!context.empty()) {
            log_file << "[" << context << "] ";
        }

        log_file << "Error: " << error << std::endl;
        log_file.close();
    }
}
} //namespace


ClientImpl::ClientImpl(const std::string_view gateway_address) {
    m_gateway_address = std::string(gateway_address);
    
    // Convert 0.0.0.0 to localhost for client connection
    // 0.0.0.0 is valid for server listening but not for client connection
    if (m_gateway_address.find("0.0.0.0") == 0) {
        m_gateway_address.replace(0, 7, "localhost");
        std::cout << "Note: Converted 0.0.0.0 to localhost for client connection" << std::endl;
    }
    
    // Create channel to Gateway
    auto channel = grpc::CreateChannel(m_gateway_address, grpc::InsecureChannelCredentials());
    m_stub = chat::ChatService::NewStub(channel);
}

ClientImpl::~ClientImpl() = default;

void ClientImpl::Run() {
    try {
        // Create client context and response
        grpc::ClientContext context;
        chat::EmptyResponse response;
        
        // Create client writer for streaming messages
        std::unique_ptr<grpc::ClientWriter<chat::TextMessage>> writer;
        try {
            writer = m_stub->SendMessages(&context, &response);
        } catch (const std::exception& e) {
            std::cerr << "Failed to create writer: " << e.what() << std::endl;
            g_logExceptionToFile(e, "SendMessages creation");
            return;
        }
        
        std::cout << "Connected to Gateway at " << m_gateway_address << std::endl;
        std::cout << "Enter messages (type 'quit' to exit):" << std::endl;
        
        std::string sender_name;
        std::cout << "Enter your name: ";
        try {
            std::getline(std::cin, sender_name);
        } catch (const std::exception& e) {
            std::cerr << "Failed to read name: " << e.what() << std::endl;
            g_logExceptionToFile(e, "Reading name");
            return;
        }
        
        std::string message_text;
        while (true) {
            try {
                std::cout << "> ";
                std::getline(std::cin, message_text);
            } catch (const std::exception& e) {
                std::cerr << "Failed to read message: " << e.what() << std::endl;
                g_logExceptionToFile(e, "Reading message");
                break;
            }
            
            if (message_text == "quit" || message_text == "exit") {
                break;
            }
            
            if (message_text.empty()) {
                continue;
            }
            
            try {
                // Create TextMessage
                chat::TextMessage msg;
                msg.set_text(message_text);
                msg.set_sender(sender_name);
                msg.set_timestamp(std::chrono::duration_cast<std::chrono::seconds>(
                    std::chrono::system_clock::now().time_since_epoch()).count());
                
                // Send message to Gateway
                if (!writer->Write(msg)) {
                    std::cerr << "Failed to send message" << std::endl;
                    g_logErrorToFile("Failed to send message via writer->Write()", "Sending message");
                    break;
                }
            } catch (const std::exception& e) {
                std::cerr << "Exception while sending message: " << e.what() << std::endl;
                g_logExceptionToFile(e, "Sending message");
                break;
            } catch (...) {
                std::cerr << "Unknown exception while sending message" << std::endl;
                g_logErrorToFile("Unknown exception", "Sending message");
                break;
            }
        }
        
        // Finish the stream
        try {
            writer->WritesDone();
            grpc::Status status = writer->Finish();
            
            if (status.ok()) {
                std::cout << "Messages sent successfully" << std::endl;
            } else {
                std::cerr << "Error: " << status.error_message() << std::endl;
                g_logErrorToFile(status.error_message(), "Finishing stream");
            }
        } catch (const std::exception& e) {
            std::cerr << "Exception while finishing stream: " << e.what() << std::endl;
            g_logExceptionToFile(e, "Finishing stream");
        } catch (...) {
            std::cerr << "Unknown exception while finishing stream" << std::endl;
            g_logErrorToFile("Unknown exception", "Finishing stream");
        }
    } catch (const std::exception& e) {
        std::cerr << "Fatal exception in Run(): " << e.what() << std::endl;
        g_logExceptionToFile(e, "Run()");
    } catch (...) {
        std::cerr << "Unknown fatal exception in Run()" << std::endl;
        g_logErrorToFile("Unknown fatal exception", "Run()");
    }
}
