#include "ServerImpl.h"
#include <iostream>

int main(int argc, char** argv) {
    // Show usage if help requested
    if (argc > 1 && (std::string(argv[1]) == "-h" || std::string(argv[1]) == "--help")) {
        std::cout << "Usage: " << argv[0] << " [server_address]" << std::endl;
        std::cout << "  server_address - Address to listen on (default: 0.0.0.0:50052)" << std::endl;
        std::cout << std::endl;
        std::cout << "Examples:" << std::endl;
        std::cout << "  " << argv[0] << "                    # Use default (0.0.0.0:50052)" << std::endl;
        std::cout << "  " << argv[0] << " localhost:50052    # Listen on localhost only" << std::endl;
        std::cout << "  " << argv[0] << " 192.168.1.100:50052 # Listen on specific IP" << std::endl;
        return 0;
    }
    
    // Default server address
    std::string server_address = "0.0.0.0:50052";
    
    // Allow override via command line argument
    if (argc > 1) {
        server_address = argv[1];
    }
    
    // Create and start the server
    ServerImpl server(server_address);
    
    std::cout << "Starting server..." << std::endl;
    server.Run();  // This will block until server is shut down
    
    return 0;
}
