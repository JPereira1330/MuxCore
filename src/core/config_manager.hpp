#pragma once

#include "models/service_config.hpp"
#include <memory>
#include <string>
#include <vector>

/**
 * @class ConfigManager
 * @brief Handles the loading and storage of service configurations from INI
 * files.
 */
class ConfigManager {
public:
  /**
   * @brief Default constructor for ConfigManager.
   */
  explicit ConfigManager() = default;

  /**
   * @brief Loads configuration data from a specified INI file.
   * @param filename Path to the configuration file.
   * @return true if the file was loaded and parsed successfully, false
   * otherwise.
   */
  bool load(const std::string &filename);

  /**
   * @brief Retrieves the list of loaded service configurations.
   * @return A constant reference to the vector of ServiceConfig pointers.
   */
  const std::vector<std::shared_ptr<ServiceConfig>> &get_services() const {
    return m_services;
  }

  /**
   * @brief Checks if any configurations have been loaded.
   * @return true if the service list is empty, false otherwise.
   */
  bool empty() const { return m_services.empty(); }

  /**
   * @brief Returns the master multiplexed port.
   */
  uint16_t get_master_port() const { return m_master_port; }

private:
  std::vector<std::shared_ptr<ServiceConfig>>
      m_services;            ///< Internal storage for loaded configurations.
  uint16_t m_master_port{0}; ///< Global output port for the multiplexer.
};