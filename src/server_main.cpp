#include <iostream>
#include <string>

#include "exceptions.hpp"
#include "server.hpp"
#include "state_store.hpp"

int main(int argc, char* argv[])
{
    std::string socket_path = "/tmp/state_repo.sock";

    if (argc > 1) {
        socket_path = argv[1];
    }

    std::cout << "State Repository Server" << std::endl;
    std::cout << "Socket path: " << socket_path << std::endl;

    state_repo::StateStore store;
    state_repo::Server server(socket_path, store);

    // Install signal handlers for graceful shutdown
    state_repo::installSignalHandlers([&server]() {
        std::cout << "\nShutting down..." << std::endl;
        server.stop();
    });

    try {
        server.start();
    } catch (const state_repo::ConnectionError& e) {
        std::cerr << "Server error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
