#pragma once

#include "task.hpp"

#include <expected>
#include <string>
#include <vector>

class Storage {
  public:
    virtual ~Storage() = default;

    [[nodiscard]]
    virtual std::expected<std::vector<Task>, std::string> get_tasks() const = 0;

    [[nodiscard]]
    virtual std::expected<Task, std::string> get_task(const Task::id_type &id) const = 0;

    [[nodiscard]]
    virtual std::expected<void, std::string> add_task(const Task &task) = 0;

    [[nodiscard]]
    virtual std::expected<void, std::string> update_task(const Task &task) = 0;

    [[nodiscard]]
    virtual std::expected<void, std::string> remove_task(const Task::id_type &id) = 0;
};
