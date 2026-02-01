#include "ClientImpl.h"
#include <iostream>
#include <string>

int main(int argc, char** argv)
{
    // Show usage if help requested
    if (argc > 1 && (std::string(argv[1]) == "-h" || std::string(argv[1]) == "--help")) {
        std::cout << "Usage: " << argv[0] << " [gateway_address]" << std::endl;
        std::cout << "  gateway_address - Gateway address to connect to (default: localhost:50051)" << std::endl;
        std::cout << std::endl;
        std::cout << "Examples:" << std::endl;
        std::cout << "  " << argv[0] << "                    # Prompt for address" << std::endl;
        std::cout << "  " << argv[0] << " localhost:50051     # Connect to localhost" << std::endl;
        std::cout << "  " << argv[0] << " 192.168.1.100:50051 # Connect to specific IP" << std::endl;
        return 0;
    }
    
    std::string gateway_address;
    
    // Get Gateway address from command line or prompt user
    if (argc > 1) {
        gateway_address = argv[1];
    } else {
        std::cout << "Enter Gateway address (e.g., localhost:50051): ";
        std::getline(std::cin, gateway_address);
        
        if (gateway_address.empty()) {
            gateway_address = "localhost:50051";  // Default
            std::cout << "Using default: " << gateway_address << std::endl;
        }
    }
    
    // Create and run client
    ClientImpl client(gateway_address);
    client.Run();
    
    return 0;
}
