#include "utils/logger.hpp"
#include <spdlog/spdlog.h>

namespace utils {

void init_logger() {
    // Set a consistent, professional logging pattern:
    // [Year-Month-Day Time.Millis] [Level] Message
    spdlog::set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] %v");
    
    // Set the default log level to INFO
    spdlog::set_level(spdlog::level::info);
    
    spdlog::info("Logging system initialized successfully.");
}

} // namespace utils
