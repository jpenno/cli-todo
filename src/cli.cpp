#include "cli.hpp"
#include "task_manager.hpp"

#include <charconv>
#include <expected>
#include <format>
#include <ostream>
#include <string>
#include <system_error>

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
        m_output << "No tasks found.\n";
        return;
    }

    m_output << std::format("{:<5} {:<12} {}\n", "ID", "STATUS", "DESCRIPTION");
    m_output << std::format("{:-<60}\n", "");

    for (const auto &task : tasks) {
        const auto status = task.completed ? "Completed" : "Pending";

        m_output << std::format("{:<5} {:<12} {}\n", task.id, status, task.description);
    }
}

std::expected<void, std::string> Cli::complete_task(const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::unexpected("need an ID");
    }

    const auto task_id = parse_task_id(args.front());
    if (!task_id) {
        return std::unexpected(task_id.error());
    }

    auto task = m_task_manager.complete_task(*task_id);
    if (!task) {
        return std::unexpected(task.error());
    }

    m_output << std::format("Task completed: {}\n", *task_id);

    return {};
}

std::expected<void, std::string> Cli::remove_task(const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::unexpected("need an ID");
    }

    const auto task_id = parse_task_id(args.front());
    if (!task_id) {
        return std::unexpected(task_id.error());
    }

    auto task = m_task_manager.remove_task(*task_id);
    if (!task) {
        return std::unexpected(task.error());
    }

    m_output << std::format("Task removed: {}\n", *task_id);

    return {};
}

std::expected<Task::id_type, std::string> Cli::parse_task_id(const std::string &arg) {
    Task::id_type id{};

    const auto [ptr, ec] = std::from_chars(arg.data(), arg.data() + arg.size(), id);

    if (ec != std::errc{} || ptr != arg.data() + arg.size()) {
        return std::unexpected(std::format("Invalid task ID: {}", arg));
    }

    return id;
}
