cmake_minimum_required(VERSION 3.14)
cmake_policy(SET CMP0135 NEW)
project(MuxCore VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find Boost
find_package(Boost REQUIRED COMPONENTS system thread program_options)

if(Boost_FOUND)
    message(STATUS "Boost version: ${Boost_VERSION}")
    message(STATUS "Boost include dirs: ${Boost_INCLUDE_DIRS}")
    message(STATUS "Boost libraries: ${Boost_LIBRARIES}")
endif()

# spdlog via FetchContent (using URL because git is not available)
include(FetchContent)
FetchContent_Declare(
  spdlog
  URL https://github.com/gabime/spdlog/archive/refs/tags/v1.13.0.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(spdlog)

# Executable
add_executable(MuxCore 
    src/main.cpp
    src/core/application.cpp
    src/core/config_manager.cpp
    src/models/service_config.cpp
    src/utils/logger.cpp
    src/utils/cli_parser.cpp
)

# Link Boost and spdlog
target_include_directories(MuxCore PRIVATE 
    ${Boost_INCLUDE_DIRS}
    src
)
target_link_libraries(MuxCore PRIVATE 
    Boost::system 
    Boost::thread 
    Boost::program_options 
    spdlog::spdlog
)
