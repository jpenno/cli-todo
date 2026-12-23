#pragma once

#include "task_manager.hpp"

#include <expected>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

struct Command {
    std::string_view name;
    std::vector<std::string> arguments;
};

[[nodiscard]]
std::expected<Command, std::string> parse_arguments(int argc, char *argv[]);

class Cli {
  public:
    explicit Cli(TaskManager &task_manager, std::ostream &output);

    [[nodiscard]]
    std::expected<void, std::string> execute(const Command &command);

  private:
    TaskManager &m_task_manager;

    [[nodiscard]]
    std::expected<void, std::string> add_task(const std::vector<std::string> &args);

    [[nodiscard]]
    std::expected<void, std::string> list_tasks() const;

    [[nodiscard]]
    std::expected<void, std::string> complete_task(const std::vector<std::string> &args);

    [[nodiscard]]
    std::expected<void, std::string> remove_task(const std::vector<std::string> &args);

    [[nodiscard]]
    std::expected<Task::id_type, std::string> parse_task_id(const std::string &arg);

    void help();

    std::ostream &m_output;
};
