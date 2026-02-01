#include "GatewayImpl.h"
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    if (argc > 1 && (std::string(argv[1]) == "-h" || std::string(argv[1]) == "--help")) {
        std::cout << "Usage: " << argv[0] << " [gateway_listen_address] [server_address]\n";
        std::cout << "\n";
        std::cout << "  gateway_listen_address - the address and port on which the gateway will listen to clients\n";
        std::cout << "                         (by default: 0.0.0.0:50051)\n";
        std::cout << "  server_address         - the address and port of the server that the gateway connects to\n";
        std::cout << "                         (by default, it will be requested in the console if not specified.)\n";
        std::cout << "\n";
        return 0;
    }

    // Значения по умолчанию
    std::string gateway_listen_address = "0.0.0.0:50051";
    std::string server_address         = "localhost:50052";  // будет переопределено, если пользователь введёт

    // 1. Адрес прослушки
    if (argc > 1) {
        gateway_listen_address = argv[1];
    }

    // 2. Адрес сервера
    if (argc > 2) {
        server_address = argv[2];
    }
    else {
        // Если второй аргумент не передан, значит запрашиваем у пользователя
        std::cout << "Enter the server address (host:port) [by default localhost:50052]: ";
        std::string input;
        std::getline(std::cin, input);

        if (!input.empty()) {
            server_address = input;
        }
        // иначе остаётся значение по умолчанию localhost:50052
    }

    GatewayImpl gateway(gateway_listen_address, server_address);

    // Определяем адрес, который увидят клиенты (0.0.0.0 → localhost для подсказки)
    std::string client_address = gateway_listen_address;
    if (client_address.find("0.0.0.0") == 0) {
        client_address.replace(0, 7, "localhost");
    }

    std::cout << "\nStarting Gateway...\n";
    std::cout << "  Listening on .......... : " << gateway_listen_address << "\n";
    std::cout << "  Clients should connect to: " << client_address << "\n";
    std::cout << "  Connecting to Server ... : " << server_address << "\n\n";

    gateway.Run();

    return 0;
}
