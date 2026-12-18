#include "cli.hpp"
#include <expected>

std::expected<Command, std::string> parse_arguments(int argc, char *argv[]) {
    if (argc < 2) {
        return std::unexpected("Missing command");
    }

    Command command = {
        .name = argv[1],
        .arguments = {},
    };

    for (int i = 2; i < argc; ++i) {
        command.arguments.emplace_back(argv[i]);
    }

    return command;
}
