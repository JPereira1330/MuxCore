#include "core/application.hpp"
#include "utils/logger.hpp"
#include <boost/version.hpp>
#include <spdlog/spdlog.h>

Application::Application() { setup_environment(); }

void Application::setup_environment() {
  utils::init_logger();
}

void Application::log_version_info() {
  spdlog::info("Boost version: {}", BOOST_VERSION);
  spdlog::info("Boost lib version: {}", BOOST_LIB_VERSION);
}

int Application::run(const std::string& config_path) {
  log_version_info();

  if (!config_path.empty()) {
    spdlog::info("Loading configuration file: {}", config_path);

    if (!m_config_manager.load(config_path)) {
      spdlog::error("Initialization failed: Failed to load configuration.");
      return EXIT_FAILURE;
    }

    if (m_config_manager.empty()) {
      spdlog::warn("Running idle: Configuration loaded but no services found.");
    } else {
      spdlog::info("Core engine ready: {} service(s) loaded.",
                   m_config_manager.get_services().size());
    }
  }

  // --- Main Application Loop/Logic would go here ---
  // Example: m_network_engine.start();

  return EXIT_SUCCESS;
}
