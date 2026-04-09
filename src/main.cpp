#include "core/application.hpp"
#include "utils/cli_parser.hpp"

int main(int argc, char **argv) {
  auto options = utils::parse_arguments(argc, argv);
  if (!options) {
    return EXIT_FAILURE;
  }

  if (options->should_exit) {
    return options->exit_code;
  }

  Application app;
  return app.run(options->config_path);
}