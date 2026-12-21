#include "cli.hpp"
#include "task.hpp"
#include "task_manager.hpp"

#include <cstdio>
#include <expected>
#include <format>
#include <ostream>
#include <print>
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
        return list_tasks();
    } else if (command.name == "complete") {
        return complete_task(command.arguments);
    } else if (command.name == "remove") {
        return remove_task(command.arguments);
    } else {
        return std::unexpected(std::format("Unknown command: {}", command.name));
    }

    return {};
}

std::expected<void, std::string> Cli::add_task(const std::vector<std::string> &args) {
    if (args.empty()) {
        return std::unexpected("add needs a description");
    }

    std::string description;
    for (const auto &arg : args) {
        if (!description.empty()) {
            description += ' ';
        }
        description += arg;
    }

    const auto add_result = m_task_manager.add_task(description);
    if (!add_result) {
        return std::unexpected(std::format("Error: {}", add_result.error()));
    }

    m_output << std::format("Task added: {}\n", description);

    return {};
}

std::expected<void, std::string> Cli::list_tasks() const {
    const auto tasks = m_task_manager.get_tasks();

    if (!tasks) {
        return std::unexpected(tasks.error());
    }

    m_output << std::format("{:<5} {:<12} {}\n", "ID", "STATUS", "DESCRIPTION");
    m_output << std::format("{:-<60}\n", "");

    for (const auto &task : *tasks) {
        const auto status = task.completed ? "Completed" : "Pending";

        m_output << std::format("{:<5} {:<12} {}\n", task.id, status, task.description);
    }

    return {};
}

std::expected<void, std::string> Cli::complete_task(const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::unexpected("need an ID");
    }

    const Task::id_type task_id = args.front();

    auto result = m_task_manager.complete_task(task_id);
    if (!result) {
        return std::unexpected(result.error());
    }

    m_output << std::format("Task completed: {}\n", task_id);

    return {};
}

std::expected<void, std::string> Cli::remove_task(const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::unexpected("need an ID");
    }

    const Task::id_type task_id = args.front();

    auto task = m_task_manager.remove_task(task_id);
    if (!task) {
        return std::unexpected(task.error());
    }

    m_output << std::format("Task removed: {}\n", task_id);

    return {};
}
