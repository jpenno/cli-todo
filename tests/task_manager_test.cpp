#include "storage/memory_storage.hpp"
#include "task.hpp"
#include "task_manager.hpp"

#include <catch2/catch_test_macros.hpp>
#include <format>

TEST_CASE("Add a task") {
    MemoryStorage storage;
    TaskManager task_manager{storage};

    const auto result = task_manager.add_task("learn cpp 23");

    REQUIRE(result.has_value());
    CHECK_FALSE(result->empty());

    const auto tasks = task_manager.get_tasks();
    REQUIRE(tasks.has_value());

    REQUIRE(tasks->size() == 1);
    CHECK(tasks->front().id == *result);
    CHECK(tasks->front().description == "learn cpp 23");
    CHECK_FALSE(tasks->front().completed);
}

TEST_CASE("Add empty description") {
    MemoryStorage storage;
    TaskManager task_manager{storage};

    const auto result = task_manager.add_task("");

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == "Task description cannot be empty");
}

TEST_CASE("Add multiple tasks") {
    MemoryStorage storage;
    TaskManager task_manager{storage};

    const auto first = task_manager.add_task("Learn C++23");
    const auto second = task_manager.add_task("Learn CMake");
    const auto third = task_manager.add_task("Learn Catch2");

    REQUIRE(first.has_value());
    REQUIRE(second.has_value());
    REQUIRE(third.has_value());

    CHECK(*first != *second);
    CHECK(*second != *third);
    CHECK(*first != *third);

    const auto tasks = task_manager.get_tasks();

    REQUIRE(tasks.has_value());
    CHECK(tasks->size() == 3);
}

TEST_CASE("Complete existing task") {
    MemoryStorage storage;
    TaskManager task_manager{storage};

    const auto add_result = task_manager.add_task("Learn C++23");
    REQUIRE(add_result.has_value());

    const auto complete_result = task_manager.complete_task(*add_result);

    REQUIRE(complete_result.has_value());

    const auto tasks = task_manager.get_tasks();
    REQUIRE(tasks.has_value());
    REQUIRE(tasks->size() == 1);

    CHECK(tasks->front().completed);
}

TEST_CASE("Cannot complete an already completed task") {
    MemoryStorage storage;
    TaskManager task_manager{storage};

    const auto add_result = task_manager.add_task("Learn C++23");
    REQUIRE(add_result.has_value());

    REQUIRE(task_manager.complete_task(*add_result).has_value());

    const auto result = task_manager.complete_task(*add_result);

    REQUIRE_FALSE(result.has_value());

    CHECK(result.error() == std::format("Task already completed: {}", *add_result));
}

TEST_CASE("Complete nonexistent task") {
    MemoryStorage storage;
    TaskManager task_manager{storage};

    const auto result = task_manager.complete_task("");

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == "Task not found: ");
}

TEST_CASE("Remove existing task") {
    MemoryStorage storage;
    TaskManager task_manager{storage};

    const auto add_result = task_manager.add_task("Test task");
    REQUIRE(add_result.has_value());

    const auto remove_result = task_manager.remove_task(*add_result);

    REQUIRE(remove_result.has_value());

    const auto tasks = task_manager.get_tasks();

    REQUIRE_FALSE(tasks.has_value());
    CHECK(tasks.error() == "Error no tasks");
}

TEST_CASE("Remove nonexistent task") {
    MemoryStorage storage;
    TaskManager task_manager{storage};

    const auto result = task_manager.remove_task("1");

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == "Error Task not found: 1");
}
