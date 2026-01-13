#ifndef AGENT_DEMO_APP_HPP
#define AGENT_DEMO_APP_HPP

#include <string>
#include <vector>

namespace agent_demo {

/// Application configuration
struct Config {
    std::string name;
    int max_connections = 10;
    bool verbose = false;
};

/// Main application class.
///
/// Demonstrates a basic structure for the demo project.
class App {
public:
    /// Constructs the application with the given configuration.
    ///
    /// @param config Application configuration
    explicit App(const Config& config);

    /// Runs the application.
    ///
    /// @return Exit code (0 for success)
    int run();

    /// Gets the application name.
    ///
    /// @return The configured application name
    std::string getName() const;

    /// Processes input data.
    ///
    /// @param input Data to process
    /// @return Processed result
    /// @throws std::invalid_argument if input is empty
    std::string processInput(const std::string& input);

private:
    Config config_;
    std::vector<std::string> history_;
};

}  // namespace agent_demo

#endif  // AGENT_DEMO_APP_HPP
