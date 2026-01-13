#include "app.hpp"

#include <algorithm>
#include <stdexcept>

namespace agent_demo {

App::App(const Config& config)
    : config_(config)
{
}

int App::run()
{
    // Application entry point
    return 0;
}

std::string App::getName() const
{
    return config_.name;
}

std::string App::processInput(const std::string& input)
{
    if (input.empty()) {
        throw std::invalid_argument("Input cannot be empty");
    }

    // Example processing: convert to uppercase
    std::string result = input;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::toupper(c); });

    history_.push_back(result);
    return result;
}

}  // namespace agent_demo
