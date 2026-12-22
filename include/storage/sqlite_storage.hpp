#pragma once

#include "storage/storage.hpp"

#include <sqlite3.h>
#include <string>

class SQLiteStorage : public Storage {
  public:
    explicit SQLiteStorage(const std::string &database_path);
    ~SQLiteStorage() override;

    SQLiteStorage(const SQLiteStorage &) = delete;
    SQLiteStorage &operator=(const SQLiteStorage &) = delete;

    std::expected<std::vector<Task>, std::string> get_tasks() const override;

    std::expected<Task, std::string> get_task(const Task::id_type &id) const override;

    std::expected<void, std::string> add_task(const Task &task) override;

    std::expected<void, std::string> update_task(const Task &task) override;

    std::expected<void, std::string> remove_task(const Task::id_type &id) override;

  private:
    sqlite3 *m_database = nullptr;
    void initialise_database();
};
