#pragma once

#include "core/config_manager.hpp"
#include <string>

/**
 * @class Application
 * @brief Orchestrates the application's lifecycle, including setup, configuration, and execution logic.
 */
class Application {
public:
    /**
     * @brief Constructor for the Application.
     */
    Application();

    /**
     * @brief Destructor for the Application.
     */
    ~Application() = default;

    /**
     * @brief Entry point for the MuxCore application logic.
     * @param config_path Optional path to the configuration file.
     * @return 0 on success, EXIT_FAILURE otherwise.
     */
    int run(const std::string& config_path);

private:
    /**
     * @brief Initializes the logging system and global environment settings.
     */
    void setup_environment();

    /**
     * @brief Prints system and library versions for debugging.
     */
    void log_version_info();

    ConfigManager m_config_manager; ///< Configuration management component.
};
