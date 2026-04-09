#include "models/service_config.hpp"

ServiceConfig::ServiceConfig(uint16_t listen_port, uint16_t target_port)
    : m_listen_port(listen_port), m_target_port(target_port) {}
