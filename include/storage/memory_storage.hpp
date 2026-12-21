#pragma once

#include "storage/storage.hpp"

class MemoryStorage : public Storage {
  public:
    std::expected<std::vector<Task>, std::string> get_tasks() const override;

    std::expected<Task, std::string> get_task(const Task::id_type &id) const override;

    std::expected<void, std::string> add_task(const Task &task) override;

    std::expected<void, std::string> update_task(const Task &task) override;

    std::expected<void, std::string> remove_task(const Task::id_type &id) override;

  private:
    std::vector<Task> m_tasks;
};
