#pragma once

#include "task.hpp"

#include <expected>
#include <string>
#include <vector>

class TaskManager {
  public:
    [[nodiscard]]
    std::expected<Task::id_type, std::string> add_task(std::string description);

    [[nodiscard]]
    std::expected<void, std::string> remove_task(Task::id_type task_id);

    [[nodiscard]]
    std::expected<void, std::string> complete_task(Task::id_type task_id);

    [[nodiscard]]
    const std::vector<Task> &get_tasks() const noexcept;

    [[nodiscard]]
    const Task *get_task(Task::id_type task_id) const noexcept;
    [[nodiscard]]
    Task *get_task(Task::id_type task_id) noexcept;

  private:
    std::vector<Task> m_tasks;
    Task::id_type m_next_task_id = 0;
};
