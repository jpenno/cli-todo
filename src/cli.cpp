#include "cli.hpp"
#include "task_manager.hpp"

#include <expected>
#include <format>
#include <ostream>
#include <string>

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

Cli::Cli(TaskManager &task_manager, std::ostream &output)
    : m_task_manager(task_manager), m_output(output) {}

std::expected<void, std::string> Cli::execute(const Command &command) {
    if (command.name == "add") {
        return add_task(command.arguments);
    } else if (command.name == "list") {
        list_tasks();
    } else {
        return std::unexpected(std::format("Unknown command: {}", command.name));
    }

    return {};
}

std::expected<void, std::string> Cli::add_task(std::vector<std::string> args) {
    if (args.empty()) {
        return std::unexpected("add needs a description");
    }

    const auto description = args.front();
    const auto add_result = m_task_manager.add_task(description);
    if (!add_result) {
        return std::unexpected(std::format("Error: {}", add_result.error()));
    }

    m_output << std::format("Task added: {}\n", description);

    return {};
}

void Cli::list_tasks() const {
    const auto tasks = m_task_manager.get_tasks();

    if (tasks.empty()) {
        m_output << std::format("No tasks found.\n");
        return;
    }

    m_output << std::format("{:<5} {:<12} {}\n", "ID", "STATUS", "DESCRIPTION");
    m_output << std::format("{:-<60}\n", "");

    for (const auto &task : tasks) {
        const auto status = task.completed ? "Completed" : "Pending";

        m_output << std::format("{:<5} {:<12} {}\n", task.id, status, task.description);
    }
}
