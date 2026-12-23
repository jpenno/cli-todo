#pragma once

#include "storage/storage.hpp"
#include "task.hpp"

#include <expected>
#include <string>
#include <vector>

class TaskManager {
  public:
    explicit TaskManager(Storage &storage);

    [[nodiscard]]
    std::expected<Task::id_type, std::string> add_task(std::string description);

    [[nodiscard]]
    std::expected<void, std::string> remove_task(Task::id_type task_id);
    [[nodiscard]]
    std::expected<void, std::string> remove_task(size_t task_id);

    [[nodiscard]]
    std::expected<void, std::string> complete_task(Task::id_type task_id);
    [[nodiscard]]
    std::expected<void, std::string> complete_task(size_t task_id);

    [[nodiscard]]
    std::expected<std::vector<Task>, std::string> get_tasks() const;

    [[nodiscard]]
    std::expected<Task, std::string> get_task(Task::id_type task_id);

  private:
    std::expected<Task, std::string> get_task_by_index(size_t);
    Storage &m_storage;
    Task::id_type m_next_task_id;
};
