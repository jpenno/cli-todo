#include "task_manager.hpp"
#include "task.hpp"

#include <algorithm>
#include <chrono>
#include <format>
#include <strings.h>
#include <utility>
#include <uuid.h>
#include <vector>

Task::id_type generate_task_id() {
    std::random_device rd;
    auto seed_data = std::array<int, std::mt19937::state_size>{};
    std::generate(std::begin(seed_data), std::end(seed_data), std::ref(rd));
    std::seed_seq seq(std::begin(seed_data), std::end(seed_data));
    std::mt19937 generator(seq);
    uuids::uuid_random_generator gen{generator};

    return uuids::to_string(gen());
}

TaskManager::TaskManager(Storage &storage) : m_storage(storage) {}

std::expected<Task::id_type, std::string> TaskManager::add_task(std::string description) {
    if (description.empty()) {
        return std::unexpected("Task description cannot be empty");
    }

    const auto task_id = generate_task_id();
    const auto add_result = m_storage.add_task(Task{
        .id = task_id,
        .description = std::move(description),
        .completed = false,
        .created_at = std::chrono::system_clock::now(),
    });

    if (!add_result) {
        return std::unexpected(add_result.error());
    }

    return task_id;
}

std::expected<void, std::string> TaskManager::remove_task(Task::id_type task_id) {
    const auto remove_result = m_storage.remove_task(task_id);
    if (!remove_result) {
        return std::unexpected(remove_result.error());
    }

    return {};
}

std::expected<void, std::string> TaskManager::remove_task(size_t task_index) {
    const auto task = get_task_by_index(task_index);
    if (!task) {
        return std::unexpected(task.error());
    }

    return remove_task(task->id);
}

std::expected<void, std::string> TaskManager::complete_task(Task::id_type task_id) {
    const auto result = m_storage.get_task(task_id);

    if (!result) {
        return std::unexpected(std::format("Task not found: {}", task_id));
    }

    auto task = *result;

    if (task.completed == true) {
        return std::unexpected(std::format("Task already completed: {}", task_id));
    }
    task.completed = true;

    return m_storage.update_task(task);
}

std::expected<void, std::string> TaskManager::complete_task(size_t task_index) {
    const auto task = get_task_by_index(task_index);
    if (!task) {
        return std::unexpected(task.error());
    }

    return complete_task(task->id);
}

std::expected<std::vector<Task>, std::string> TaskManager::get_tasks() const {
    return m_storage.get_tasks();
}

std::expected<Task, std::string> TaskManager::get_task(Task::id_type task_id) {
    return m_storage.get_task(task_id);
}

std::expected<Task, std::string> TaskManager::get_task_by_index(size_t task_id) {
    auto tasks = m_storage.get_tasks();
    if (!tasks) {
        return std::unexpected(tasks.error());
    }

    if (task_id == 0 || task_id > tasks->size()) {
        return std::unexpected(std::format("Task not found: {}", task_id));
    }

    return (*tasks)[task_id - 1];
}
