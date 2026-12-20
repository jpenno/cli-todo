#include "task_manager.hpp"
#include "task.hpp"

#include <algorithm>
#include <chrono>
#include <format>
#include <utility>

std::expected<Task::id_type, std::string> TaskManager::add_task(std::string description) {
    if (description.empty()) {
        return std::unexpected("Task description cannot be empty");
    }

    const auto task_id = m_next_task_id++;

    m_tasks.push_back(Task{
        .id = task_id,
        .description = std::move(description),
        .completed = false,
        .created_at = std::chrono::system_clock::now(),
    });

    return task_id;
}

std::expected<void, std::string> TaskManager::remove_task(Task::id_type task_id) {
    const auto it = std::ranges::find(m_tasks, task_id, &Task::id);

    if (it == m_tasks.end()) {
        return std::unexpected(std::format("Task not found: {}", task_id));
    }

    m_tasks.erase(it);

    return {};
}

std::expected<void, std::string> TaskManager::complete_task(Task::id_type task_id) {
    const auto task = get_task(task_id);

    if (task == nullptr) {
        return std::unexpected(std::format("Task not found: {}", task_id));
    }

    if (task->completed == true) {
        return std::unexpected(std::format("Task already completed: {}", task_id));
    }

    task->completed = true;

    return {};
}

const std::vector<Task> &TaskManager::get_tasks() const noexcept { return m_tasks; }

const Task *TaskManager::get_task(Task::id_type task_id) const noexcept {
    const auto it = std::ranges::find(m_tasks, task_id, &Task::id);

    return it != m_tasks.end() ? &*it : nullptr;
}

Task *TaskManager::get_task(Task::id_type task_id) noexcept {
    const auto it = std::ranges::find(m_tasks, task_id, &Task::id);

    return it != m_tasks.end() ? &*it : nullptr;
}
