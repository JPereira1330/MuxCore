#include "utils/cli_parser.hpp"
#include <boost/program_options.hpp>
#include <iostream>
#include <spdlog/spdlog.h>

namespace boost_po = boost::program_options;

namespace utils {

std::optional<AppOptions> parse_arguments(int argc, char **argv) {
  AppOptions options;
  boost_po::options_description desc("Allowed options");

  desc.add_options()("help,h", "Produce help message")(
      "config,c", boost_po::value<std::string>(),
      "Set configuration file path");

  try {
    boost_po::variables_map vm;
    boost_po::store(boost_po::parse_command_line(argc, argv, desc), vm);
    boost_po::notify(vm);

    if (vm.count("help")) {
      std::cout << desc << std::endl;
      options.should_exit = true;
      options.exit_code = EXIT_SUCCESS;
      return options;
    }

    if (vm.count("config")) {
      options.config_path = vm["config"].as<std::string>();
    } else {
      spdlog::warn("No configuration file provided. Use --config <file>");
    }

  } catch (const std::exception &e) {
    spdlog::error("Command line error: {}", e.what());
    return std::nullopt;
  }

  return options;
}

} // namespace utils
