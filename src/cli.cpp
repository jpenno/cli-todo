#include "cli.hpp"
#include "task.hpp"
#include "task_manager.hpp"

#include <cstddef>
#include <expected>
#include <format>
#include <ostream>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <system_error>

namespace {
std::expected<size_t, std::string> parse_user_id(std::string input) {
    size_t user_id{};

    const auto [ptr, ec] = std::from_chars(input.data(), input.data() + input.size(), user_id);

    if (ec != std::errc{} || ptr != input.data() + input.size()) {
        return std::unexpected("Invalid task ID");
    }

    return user_id;
}

} // namespace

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
    } else if (command.name == "help") {
        help();
    } else {
        return std::unexpected(std::format("Unknown command: {}", command.name));
    }

    return {};
}

void Cli::help() {
    std::println(R"(commands:
    add <description>
    list
    complete <ID>
    remove <ID>
            )");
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

    for (const auto &[index, task] : std::views::enumerate(*tasks)) {
        const auto status = task.completed ? "Completed" : "Pending";

        m_output << std::format("{:<5} {:<12} {}\n", index + 1, status, task.description);
    }

    return {};
}

std::expected<void, std::string> Cli::complete_task(const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::unexpected("need an ID");
    }

    const auto user_id = parse_user_id(args.front());
    if (!user_id) {
        return std::unexpected(user_id.error());
    }

    const auto result = m_task_manager.complete_task(*user_id);
    if (!result) {
        return std::unexpected(result.error());
    }

    m_output << std::format("Task completed: {}\n", *user_id);

    return {};
}

std::expected<void, std::string> Cli::remove_task(const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::unexpected("need an ID");
    }

    const auto user_id = parse_user_id(args.front());
    if (!user_id) {
        return std::unexpected(user_id.error());
    }

    auto task = m_task_manager.remove_task(*user_id);
    if (!task) {
        return std::unexpected(task.error());
    }

    m_output << std::format("Task removed: {}\n", *user_id);

    return {};
}
