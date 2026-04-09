#pragma once

/**
 * @namespace utils
 * @brief General utility functions and components for the project.
 */
namespace utils {
    /**
     * @brief Initializes the global logging system (spdlog).
     * 
     * Configures the console output pattern, default log levels, and
     * prepares any additional log sinks (like file logging) that might be needed.
     */
    void init_logger();
}
