#include "storage/memory_storage.hpp"

#include <expected>
#include <format>

std::expected<Task, std::string> MemoryStorage::get_task(const Task::id_type &task_id) const {
    const auto it = std::ranges::find(m_tasks, task_id, &Task::id);
    if (it == m_tasks.end()) {
        return std::unexpected(std::format("Error Task not found: {}", task_id));
    }

    return *it;
}

std::expected<std::vector<Task>, std::string> MemoryStorage::get_tasks() const {
    if (m_tasks.empty()) {
        return std::unexpected("Error no tasks");
    }

    return m_tasks;
}

std::expected<void, std::string> MemoryStorage::add_task(const Task &task) {
    m_tasks.push_back(task);

    return {};
}

std::expected<void, std::string> MemoryStorage::update_task(const Task &task) {
    auto it = std::ranges::find(m_tasks, task.id, &Task::id);
    if (it == m_tasks.end()) {
        return std::unexpected(std::format("Error Task not found: {}", task.id));
    }

    *it = task;

    return {};
}

std::expected<void, std::string> MemoryStorage::remove_task(const Task::id_type &task_id) {
    auto it = std::ranges::find(m_tasks, task_id, &Task::id);
    if (it == m_tasks.end()) {
        return std::unexpected(std::format("Error Task not found: {}", task_id));
    }

    m_tasks.erase(it);

    return {};
}
