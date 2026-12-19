#include "cli.hpp"
#include "task_manager.hpp"

#include <cstdlib>
#include <iostream>
#include <print>

int main(int argc, char *argv[]) {
    TaskManager task_manager;
    Cli cli{task_manager, std::cout};

    auto command = parse_arguments(argc, argv);

    if (!command) {
        std::println(stderr, "Error: {}", command.error());
        return EXIT_FAILURE;
    }

    auto result = cli.execute(*command);

    if (!result) {
        std::println(stderr, "Error: {}", result.error());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
