#include <iostream>
#include <sstream>
#include <string>

#include "client.hpp"
#include "exceptions.hpp"

void printUsage()
{
    std::cout << "Commands:" << std::endl;
    std::cout << "  SET <key> <value>  - Store a key-value pair" << std::endl;
    std::cout << "  GET <key>          - Retrieve a value by key" << std::endl;
    std::cout << "  LIST               - List all keys" << std::endl;
    std::cout << "  DELETE <key>       - Remove a key-value pair" << std::endl;
    std::cout << "  QUIT               - Exit the client" << std::endl;
    std::cout << "  HELP               - Show this message" << std::endl;
}

int main(int argc, char* argv[])
{
    std::string socket_path = "/tmp/state_repo.sock";

    if (argc > 1) {
        socket_path = argv[1];
    }

    std::cout << "State Repository Client" << std::endl;
    std::cout << "Connecting to: " << socket_path << std::endl;

    state_repo::Client client(socket_path);

    try {
        client.connect();
        std::cout << "Connected. Type HELP for available commands." << std::endl;
    } catch (const state_repo::ConnectionError& e) {
        std::cerr << "Connection failed: " << e.what() << std::endl;
        return 1;
    }

    std::string line;
    std::cout << "> ";

    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            std::cout << "> ";
            continue;
        }

        std::istringstream iss(line);
        std::string command;
        iss >> command;

        try {
            if (command == "SET") {
                std::string key;
                iss >> key;

                if (key.empty()) {
                    std::cout << "Usage: SET <key> <value>" << std::endl;
                    std::cout << "> ";
                    continue;
                }

                // Get the rest of the line as value
                std::string value;
                std::getline(iss >> std::ws, value);

                if (value.empty()) {
                    std::cout << "Usage: SET <key> <value>" << std::endl;
                    std::cout << "> ";
                    continue;
                }

                client.set(key, value);
                std::cout << "OK" << std::endl;

            } else if (command == "GET") {
                std::string key;
                iss >> key;

                if (key.empty()) {
                    std::cout << "Usage: GET <key>" << std::endl;
                    std::cout << "> ";
                    continue;
                }

                auto value = client.get(key);
                if (value.has_value()) {
                    std::cout << "VALUE " << value.value() << std::endl;
                } else {
                    std::cout << "NOT_FOUND" << std::endl;
                }

            } else if (command == "LIST") {
                auto keys = client.list();
                std::cout << "COUNT " << keys.size() << std::endl;
                for (const auto& key : keys) {
                    std::cout << key << std::endl;
                }

            } else if (command == "DELETE") {
                std::string key;
                iss >> key;

                if (key.empty()) {
                    std::cout << "Usage: DELETE <key>" << std::endl;
                    std::cout << "> ";
                    continue;
                }

                if (client.remove(key)) {
                    std::cout << "OK" << std::endl;
                } else {
                    std::cout << "NOT_FOUND" << std::endl;
                }

            } else if (command == "QUIT" || command == "quit" || command == "EXIT" || command == "exit") {
                std::cout << "Goodbye!" << std::endl;
                break;

            } else if (command == "HELP" || command == "help") {
                printUsage();

            } else {
                std::cout << "Unknown command: " << command << std::endl;
                std::cout << "Type HELP for available commands." << std::endl;
            }

        } catch (const state_repo::ConnectionError& e) {
            std::cerr << "Connection error: " << e.what() << std::endl;
            break;
        } catch (const state_repo::ProtocolError& e) {
            std::cout << "ERROR " << e.what() << std::endl;
        }

        std::cout << "> ";
    }

    return 0;
}
