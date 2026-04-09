#pragma once

#include <optional>
#include <string>

namespace utils {

/**
 * @struct AppOptions
 * @brief Holds the results of command-line argument parsing.
 */
struct AppOptions {
    std::string config_path;    ///< Path to the loaded configuration file.
    bool should_exit = false;   ///< If true, the application should exit (e.g., after printing help).
    int exit_code = 0;          ///< Recommended exit code if should_exit is true.
};

/**
 * @brief Parses command-line arguments using boost::program_options.
 * @param argc Argument count from main.
 * @param argv Argument vector from main.
 * @return An optional containing AppOptions if parsing followed logic, or std::nullopt on error.
 */
std::optional<AppOptions> parse_arguments(int argc, char** argv);

} // namespace utils
