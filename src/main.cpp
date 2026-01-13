#include "app.hpp"

#include <iostream>

int main(int argc, char* argv[])
{
    agent_demo::Config config;
    config.name = "AgentDemo";
    config.verbose = (argc > 1);

    agent_demo::App app(config);

    if (config.verbose) {
        std::cout << "Starting " << app.getName() << "...\n";
    }

    return app.run();
}
