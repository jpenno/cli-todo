#include "task.hpp"
#include "task_manager.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Add a task") {
    TaskManager task_manager;
    const auto result = task_manager.add_task("learn cpp 23");

    REQUIRE(result.has_value());
    CHECK(result.value() == *result);
}

TEST_CASE("Add empty description") {
    TaskManager task_manager;
    const auto result = task_manager.add_task("");

    REQUIRE_FALSE(result.has_value());
    REQUIRE(result.error() == "Task description cannot be empty");
}

TEST_CASE("Add multiple tasks") {
    TaskManager task_manager;

    auto result = task_manager.add_task("learn cpp 23");
    REQUIRE(result.has_value());
    CHECK(result.value() == *result);

    result = task_manager.add_task("learn cpp 23");
    REQUIRE(result.has_value());
    CHECK(result.value() == *result);

    result = task_manager.add_task("learn cpp 23");
    REQUIRE(result.has_value());
    CHECK(result.value() == *result);

    result = task_manager.add_task("learn cpp 23");
    REQUIRE(result.has_value());
    CHECK(result.value() == *result);
}

TEST_CASE("Get existing task") {
    TaskManager task_manager;

    const auto add_result = task_manager.add_task("learn cpp 23");
    const Task *task = task_manager.get_task(*add_result);

    REQUIRE(task != nullptr);
    CHECK(task->id == *add_result);
    CHECK(task->description == "learn cpp 23");
}

TEST_CASE("Get nonexistent task") {
    TaskManager task_manager;

    const auto add_result = task_manager.add_task("learn cpp 23");
    const Task *task = task_manager.get_task("");

    REQUIRE(task == nullptr);
}

TEST_CASE("Complete existing task") {
    TaskManager task_manager;

    const auto add_result = task_manager.add_task("learn cpp 23");
    REQUIRE(add_result.has_value());

    const auto complet_result = task_manager.complete_task(add_result.value());
    REQUIRE(complet_result.has_value());
    const Task *task = task_manager.get_task(add_result.value());

    REQUIRE(task != nullptr);
    CHECK(task->completed);
}

TEST_CASE("Cannot complete an already completed task") {
    TaskManager tm;

    const auto add_result = tm.add_task("learn cpp 23");
    REQUIRE(add_result.has_value());

    REQUIRE(tm.complete_task(*add_result).has_value());

    const auto result = tm.complete_task(*add_result);

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == std::format("Task already completed: {}", *add_result));
}

TEST_CASE("Complete nonexistent task") {
    TaskManager tm;

    const auto result = tm.complete_task("");

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == "Task not found: ");
}

TEST_CASE("Remove existing task", "[TaskManager]") {
    TaskManager task_manager;

    auto add_result = task_manager.add_task("Test task");

    REQUIRE(add_result.has_value());

    auto remove_result = task_manager.remove_task(add_result.value());

    REQUIRE(remove_result.has_value());

    CHECK(task_manager.get_task(*add_result) == nullptr);
    CHECK(task_manager.get_tasks().empty());
}

TEST_CASE("Remove nonexistent task") {
    TaskManager task_manager;

    const auto add_result = task_manager.add_task("learn cpp 23");

    const auto remove_result = task_manager.remove_task("1");

    REQUIRE_FALSE(remove_result.has_value());
    CHECK(remove_result.error() == "Task not found: 1");
}
