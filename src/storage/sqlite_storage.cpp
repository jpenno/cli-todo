#include "storage/sqlite_storage.hpp"

#include <format>
#include <sqlite3.h>
#include <stdexcept>
#include <string>

SQLiteStorage::SQLiteStorage(const std::string &database_path) {
    const int result = sqlite3_open(database_path.c_str(), &m_database);

    if (result != SQLITE_OK) {
        const std::string error = sqlite3_errmsg(m_database);

        sqlite3_close(m_database);
        m_database = nullptr;

        throw std::runtime_error(std::format("Failed to open database: {}", error));
    }

    initialise_database();
}

SQLiteStorage::~SQLiteStorage() {
    if (m_database != nullptr) {
        sqlite3_close(m_database);
    }
}

void SQLiteStorage::initialise_database() {
    constexpr const char *sql = R"(
        CREATE TABLE IF NOT EXISTS tasks(
            id TEXT PRIMARY KEY,
            description TEXT NOT NULL,
            completed INTEGER NOT NULL DEFAULT 0,
            created_at TEXT NOT NULL
        );
    )";

    char *error_message = nullptr;

    const int result = sqlite3_exec(m_database, sql, nullptr, nullptr, &error_message);

    if (result != SQLITE_OK) {
        const std::string error = error_message;
        sqlite3_free(error_message);

        throw std::runtime_error(std::format("Failed to initialise data base: {}", error));
    }
}

std::expected<Task, std::string> SQLiteStorage::get_task(const Task::id_type &task_id) const {
    (void)task_id;
    return std::unexpected("not implemeted yet");
}

std::expected<std::vector<Task>, std::string> SQLiteStorage::get_tasks() const {
    return std::unexpected("not implemeted yet");
}

std::expected<void, std::string> SQLiteStorage::add_task(const Task &task) {
    constexpr const char *sql = R"(
        INSERT INTO tasks (id, description, completed, created_at)
        VALUES (?, ?, ?, CURRENT_TIMESTAMP);
    )";

    sqlite3_stmt *statement = nullptr;

    // Prepare the SQL statement
    int result = sqlite3_prepare_v2(m_database, sql, -1, &statement, nullptr);
    if (result != SQLITE_OK) {
        return std::unexpected(sqlite3_errmsg(m_database));
    }

    // Bind task ID
    result = sqlite3_bind_text(statement, 1, task.id.c_str(), -1, SQLITE_TRANSIENT);
    if (result != SQLITE_OK) {
        const std::string error = sqlite3_errmsg(m_database);
        sqlite3_finalize(statement);
        return std::unexpected(error);
    }

    // Bind description
    result = sqlite3_bind_text(statement, 2, task.description.c_str(), -1, SQLITE_TRANSIENT);
    if (result != SQLITE_OK) {
        const std::string error = sqlite3_errmsg(m_database);
        sqlite3_finalize(statement);
        return std::unexpected(error);
    }

    // Bind completed status.
    result = sqlite3_bind_int(statement, 3, task.completed ? 1 : 0);
    if (result != SQLITE_OK) {
        const std::string error = sqlite3_errmsg(m_database);
        sqlite3_finalize(statement);
        return std::unexpected(error);
    }

    // Execute the INSERT statment.
    result = sqlite3_step(statement);

    if (result != SQLITE_DONE) {
        const std::string error = sqlite3_errmsg(m_database);
        sqlite3_finalize(statement);
        return std::unexpected(error);
    }

    sqlite3_finalize(statement);

    return {};
}

std::expected<void, std::string> SQLiteStorage::update_task(const Task &task) {
    (void)task;
    return std::unexpected("not implemeted yet");
}

std::expected<void, std::string> SQLiteStorage::remove_task(const Task::id_type &task_id) {
    (void)task_id;
    return std::unexpected("not implemeted yet");
}
