#include "storage/sqlite_storage.hpp"
#include "task.hpp"

#include <chrono>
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
            created_at INTEGER NOT NULL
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
    constexpr const char *sql = R"(
        SELECT id, description, completed, created_at
        FROM tasks
        WHERE id = ?;
    )";

    sqlite3_stmt *statement = nullptr;

    // Prepare SQL statement.
    int result = sqlite3_prepare_v2(m_database, sql, -1, &statement, nullptr);

    if (result != SQLITE_OK) {
        return std::unexpected(sqlite3_errmsg(m_database));
    }

    // Bind task ID.
    result = sqlite3_bind_text(statement, 1, task_id.c_str(), -1, SQLITE_TRANSIENT);

    if (result != SQLITE_OK) {
        const std::string error = sqlite3_errmsg(m_database);
        sqlite3_finalize(statement);
        return std::unexpected(error);
    }

    // Execute SELECT.
    result = sqlite3_step(statement);

    if (result == SQLITE_DONE) {
        sqlite3_finalize(statement);
        return std::unexpected("task not found");
    }

    if (result != SQLITE_ROW) {
        const std::string error = sqlite3_errmsg(m_database);
        sqlite3_finalize(statement);
        return std::unexpected(error);
    }

    // Extract task information.
    const auto *id_text = sqlite3_column_text(statement, 0);
    const auto *description_text = sqlite3_column_text(statement, 1);
    const auto created_at = sqlite3_column_int64(statement, 3);
    const auto time_stamp =
        std::chrono::system_clock::time_point{std::chrono::milliseconds{created_at}};

    Task task{
        .id = reinterpret_cast<const char *>(id_text),
        .description = reinterpret_cast<const char *>(description_text),
        .completed = sqlite3_column_int(statement, 2) != 0,
        .created_at = time_stamp,
    };

    sqlite3_finalize(statement);

    return std::move(task);
}

std::expected<std::vector<Task>, std::string> SQLiteStorage::get_tasks() const {
    constexpr const char *sql = R"(
        SELECT id, description, completed, created_at
        FROM tasks
        ORDER BY created_at DESC;
    )";

    sqlite3_stmt *statement = nullptr;
    const int result = sqlite3_prepare_v2(m_database, sql, -1, &statement, nullptr);
    if (result != SQLITE_OK) {
        return std::unexpected(sqlite3_errmsg(m_database));
    }

    std::vector<Task> tasks;
    while (sqlite3_step(statement) == SQLITE_ROW) {
        const auto *id = sqlite3_column_text(statement, 0);
        const auto description = sqlite3_column_text(statement, 1);

        const auto completed = sqlite3_column_int(statement, 2) != 0;
        const auto created_at = sqlite3_column_int64(statement, 3);

        const auto time_stamp =
            std::chrono::system_clock::time_point{std::chrono::milliseconds{created_at}};

        tasks.push_back(Task{
            .id = reinterpret_cast<const char *>(id),
            .description = reinterpret_cast<const char *>(description),
            .completed = completed,
            .created_at = time_stamp,
        });
    }

    sqlite3_finalize(statement);

    return tasks;
}

std::expected<void, std::string> SQLiteStorage::add_task(const Task &task) {
    constexpr const char *sql = R"(
        INSERT INTO tasks (id, description, completed, created_at)
        VALUES (?, ?, ?, ?);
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
    // Bind created_at status.
    const auto created_at =
        std::chrono::duration_cast<std::chrono::milliseconds>(task.created_at.time_since_epoch())
            .count();

    result = sqlite3_bind_int64(statement, 4, static_cast<sqlite3_int64>(created_at));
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
    constexpr const char *sql = R"(
        UPDATE tasks
        SET description = ?,
            completed = ?
        WHERE id = ?;
    )";

    sqlite3_stmt *raw_statement = nullptr;

    int result = sqlite3_prepare_v2(m_database, sql, -1, &raw_statement, nullptr);
    if (result != SQLITE_OK) {
        return std::unexpected(sqlite3_errmsg(m_database));
    }

    // Ensure the statement is finalised on every return path.
    std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)> statement{
        raw_statement,
        &sqlite3_finalize,
    };

    // Bind description (parameter 1).
    result = sqlite3_bind_text(statement.get(), 1, task.description.c_str(), -1, SQLITE_TRANSIENT);
    if (result != SQLITE_OK) {
        return std::unexpected(sqlite3_errmsg(m_database));
    }

    // Bind completed (parameter 2).
    result = sqlite3_bind_int(statement.get(), 2, task.completed ? 1 : 0);
    if (result != SQLITE_OK) {
        return std::unexpected(sqlite3_errmsg(m_database));
    }

    // Bind ID (parameter 3).
    result = sqlite3_bind_text(statement.get(), 3, task.id.c_str(), -1, SQLITE_TRANSIENT);
    if (result != SQLITE_OK) {
        return std::unexpected(sqlite3_errmsg(m_database));
    }

    // Execute UPDATE
    result = sqlite3_step(statement.get());
    if (result != SQLITE_DONE) {
        return std::unexpected(sqlite3_errmsg(m_database));
    }

    // Check whether a task was actually updated.
    if (sqlite3_changes(m_database) == 0) {
        return std::unexpected("Task not found");
    }

    return {};
}

std::expected<void, std::string> SQLiteStorage::remove_task(const Task::id_type &task_id) {
    constexpr const char *sql = R"(
        DELETE FROM tasks
        WHERE id = ?;
    )";

    sqlite3_stmt *statement = nullptr;

    int result = sqlite3_prepare_v2(m_database, sql, -1, &statement, nullptr);
    if (result != SQLITE_OK) {
        return std::unexpected(sqlite3_errmsg(m_database));
    }

    result = sqlite3_bind_text(statement, 1, task_id.c_str(), -1, SQLITE_TRANSIENT);
    if (result != SQLITE_OK) {
        const std::string error = sqlite3_errmsg(m_database);
        sqlite3_finalize(statement);
        return std::unexpected(error);
    }

    result = sqlite3_step(statement);
    if (result != SQLITE_DONE) {
        const std::string error = sqlite3_errmsg(m_database);
        sqlite3_finalize(statement);
        return std::unexpected(error);
    }

    const int changes = sqlite3_changes(m_database);

    sqlite3_finalize(statement);

    if (changes == 0) {
        return std::unexpected("task not found");
    }

    return {};
}
