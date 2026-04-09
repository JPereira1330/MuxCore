#include "core/config_manager.hpp"
#include <boost/algorithm/string.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/property_tree/ini_parser.hpp>
#include <boost/property_tree/ptree.hpp>
#include <spdlog/spdlog.h>

namespace boost_pt = boost::property_tree;

bool ConfigManager::load(const std::string &filename) {
  boost_pt::ptree tree;
  const std::string SECTION_ROUTING = "ROUTING";
  const std::string SECTION_GENERAL = "GENERAL";

  try {
    boost_pt::ini_parser::read_ini(filename, tree);

    // Read General Settings
    m_master_port = tree.get<uint16_t>(SECTION_GENERAL + ".MASTER_PORT", 0);
    if (m_master_port == 0) {
      spdlog::warn(
          "MASTER_PORT not defined in [GENERAL], using default (none).");
    } else {
      spdlog::info("Master Output Port: {}", m_master_port);
    }

    // Read Routing
    auto section_routing = tree.get_child_optional(SECTION_ROUTING);
    if (!section_routing) {
      spdlog::error("Section {} does not exist in file {}", SECTION_ROUTING,
                    filename);
      return false;
    }

    m_services.clear();
    spdlog::info("Mapping network routes...");

    for (const auto &[key, node] : *section_routing) {
      std::string raw_target_port = node.get_value<std::string>();

      // Remove comments from the line
      auto comment_pos = raw_target_port.find_first_of("#;");
      if (comment_pos != std::string::npos) {
        raw_target_port.erase(comment_pos);
      }
      boost::algorithm::trim(raw_target_port);

      if (raw_target_port.empty()) {
        continue;
      }

      try {
        uint16_t listen_port = boost::lexical_cast<uint16_t>(key);
        uint16_t target_port = boost::lexical_cast<uint16_t>(raw_target_port);

        auto service =
            std::make_shared<ServiceConfig>(listen_port, target_port);

        m_services.push_back(service);
        spdlog::info("Route Configured -> Listen: {} | Target: {}",
                     service->get_listen_port(), service->get_target_port());
      } catch (const std::exception &e) {
        spdlog::error("Invalid mapping for '{} = {}': {}", key, raw_target_port,
                      e.what());
        return false;
      }
    }

  } catch (const std::exception &e) {
    spdlog::error("Error processing configuration: {}", e.what());
    return false;
  }

  return true;
}
