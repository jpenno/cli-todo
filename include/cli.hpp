#pragma once

#include <expected>
#include <string>
#include <string_view>
#include <vector>

struct Command {
    std::string_view name;
    std::vector<std::string> arguments;
};

[[nodiscard]]
std::expected<Command, std::string> parse_arguments(int argc, char *argv[]);
