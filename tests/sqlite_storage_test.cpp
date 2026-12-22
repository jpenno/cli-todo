#include "storage/sqlite_storage.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("SQLiteStorage can add a task", "[sqlite][add]") {
    SQLiteStorage storage{":memory:"};

    const Task task{
        .id = "test-id",
        .description = "Buy groceries",
        .completed = false,
        .created_at = std::chrono::system_clock::now(),
    };

    const auto result = storage.add_task(task);

    REQUIRE(result.has_value());

    const auto stored_task = storage.get_task(task.id);

    REQUIRE(stored_task.has_value());
    CHECK(stored_task->id == task.id);
    CHECK(stored_task->description == "Buy groceries");
    CHECK_FALSE(stored_task->completed);
}

TEST_CASE("SQLiteStorage retrieves a task by ID", "[sqlite]") {
    SQLiteStorage storage{":memory:"};

    Task task{.id = "task-1",
              .description = "Learn C++",
              .completed = false,
              .created_at = std::chrono::system_clock::time_point{std::chrono::milliseconds{1000}}};

    REQUIRE(storage.add_task(task));

    auto result = storage.get_task("task-1");

    REQUIRE(result.has_value());

    CHECK(result->id == "task-1");
    CHECK(result->description == "Learn C++");
    CHECK(result->completed == false);
}

TEST_CASE("SQLiteStorage returns error when task does not exist", "[sqlite]") {
    SQLiteStorage storage{":memory:"};

    auto result = storage.get_task("non-existent");

    REQUIRE_FALSE(result.has_value());

    CHECK(result.error() == "task not found");
}

TEST_CASE("SQLiteStorage retrieves completed task", "[sqlite]") {
    SQLiteStorage storage{":memory:"};

    Task task{.id = "task-1",
              .description = "Finish SQLite implementation",
              .completed = true,
              .created_at = std::chrono::system_clock::now()};

    REQUIRE(storage.add_task(task));

    auto result = storage.get_task("task-1");

    REQUIRE(result.has_value());

    CHECK(result->completed);
}

TEST_CASE("SQLiteStorage preserves task creation timestamp", "[sqlite]") {
    SQLiteStorage storage{":memory:"};

    const auto timestamp =
        std::chrono::system_clock::time_point{std::chrono::milliseconds{1735000000000}};

    Task task{.id = "task-1",
              .description = "Test timestamp",
              .completed = false,
              .created_at = timestamp};

    REQUIRE(storage.add_task(task));

    auto result = storage.get_task("task-1");

    REQUIRE(result.has_value());

    CHECK(result->created_at == timestamp);
}

TEST_CASE("SQLiteStorage returns empty tasks when database is empty", "[sqlite]") {
    SQLiteStorage storage{":memory:"};

    auto result = storage.get_tasks();

    REQUIRE(result.has_value());
    REQUIRE(result->empty());
}

TEST_CASE("SQLiteStorage retrieves all tasks", "[sqlite]") {
    SQLiteStorage storage{":memory:"};

    const Task task1{
        .id = "task-1",
        .description = "Learn C++",
        .completed = false,
        .created_at = std::chrono::system_clock::time_point{std::chrono::milliseconds{1000}},
    };

    const Task task2{
        .id = "task-2",
        .description = "Learn SQLite",
        .completed = true,
        .created_at = std::chrono::system_clock::time_point{std::chrono::milliseconds{2000}},
    };

    REQUIRE(storage.add_task(task1));
    REQUIRE(storage.add_task(task2));

    auto result = storage.get_tasks();

    REQUIRE(result.has_value());
    REQUIRE(result->size() == 2);

    CHECK((*result)[0].id == "task-2");
    CHECK((*result)[0].description == "Learn SQLite");
    CHECK((*result)[0].completed == true);

    CHECK((*result)[1].id == "task-1");
    CHECK((*result)[1].description == "Learn C++");
    CHECK((*result)[1].completed == false);
}

TEST_CASE("SQLiteStorage remove task", "[sqlite][remove]") {
    SQLiteStorage storage{":memory:"};

    const Task task{
        .id = "task-1",
        .description = "Learn C++",
        .completed = false,
        .created_at = std::chrono::system_clock::time_point{std::chrono::milliseconds{1000}},
    };

    REQUIRE(storage.add_task(task));

    const auto result = storage.remove_task(task.id);

    REQUIRE(result.has_value());

    const auto tasks = storage.get_task(task.id);

    CHECK_FALSE(tasks.has_value());
}

TEST_CASE("SQLiteStorage cannot remove a non-existent task", "[sqlite]") {
    SQLiteStorage storage{":memory:"};

    auto result = storage.remove_task("non-existent");

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == "task not found");
}

TEST_CASE("SQLiteStorage updates a task") {
    SQLiteStorage storage{":memory:"};

    Task task{
        .id = "task-123",
        .description = "Original description",
        .completed = false,
        .created_at = std::chrono::system_clock::time_point{std::chrono::milliseconds{1000}},
    };

    REQUIRE(storage.add_task(task));

    task.description = "Updated description";
    task.completed = true;

    REQUIRE(storage.update_task(task));

    auto result = storage.get_task(task.id);

    REQUIRE(result);
    CHECK(result->description == "Updated description");
    CHECK(result->completed == true);
}

TEST_CASE("SQLiteStorage cannot update a missing task") {
    SQLiteStorage storage{":memory:"};

    Task task{
        .id = "missing-task",
        .description = "Updated description",
        .completed = true,
        .created_at = std::chrono::system_clock::time_point{std::chrono::milliseconds{1000}},
    };

    auto result = storage.update_task(task);

    REQUIRE_FALSE(result);
    CHECK(result.error() == "Task not found");
}
