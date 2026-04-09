#pragma once

#include <atomic>
#include <cstdint>
#include <string>

/**
 * @class ServiceConfig
 * @brief Represents a service's configuration and current runtime state.
 */
class ServiceConfig {
public:
  /**
   * @brief Constructs a service routing configuration.
   * @param listen_port Local port to listen on.
   * @param target_port Destination port on the remote side.
   */
  ServiceConfig(uint16_t listen_port, uint16_t target_port);

  ~ServiceConfig() = default;

  // --- Getters (Thread-safe for immutable data) ---

  uint16_t get_listen_port() const { return m_listen_port; }
  uint16_t get_target_port() const { return m_target_port; }

  // --- Runtime State Management ---

  /**
   * @brief Sets the internal socket handle.
   * @param handle The system-level socket identifier.
   */
  void set_handle(uint16_t handle) { m_handle = handle; }
  uint16_t get_handle() const { return m_handle; }

  /**
   * @brief Updates the running status of the service.
   * @param status True if server is active, false otherwise.
   */
  void set_running(bool status) { m_running.store(status); }

  /**
   * @brief Atomic check of the service status.
   * @return Current running state.
   */
  bool is_running() const { return m_running.load(); }

private:
  const uint16_t m_listen_port;       ///< Local Listener Port (Immutable)
  const uint16_t m_target_port;       ///< Remote Target Port (Immutable)
  uint16_t m_handle{0};               ///< Runtime Socket Handle
  std::atomic<bool> m_running{false}; ///< Thread-safe status flag
};