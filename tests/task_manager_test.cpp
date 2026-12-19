#include "task.hpp"
#include "task_manager.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Add a task") {
    TaskManager tm = TaskManager();
    const auto result = tm.add_task("learn cpp 23");

    REQUIRE(result.has_value());
    CHECK(result.value() == 0);
}

TEST_CASE("Add empty description") {
    TaskManager tm = TaskManager();
    const auto result = tm.add_task("");

    REQUIRE(result.error() == "Task desicrption can not be empty");
}

TEST_CASE("Add multiple tasks") {
    TaskManager tm = TaskManager();

    auto result = tm.add_task("learn cpp 23");
    REQUIRE(result.has_value());
    CHECK(result.value() == 0);

    result = tm.add_task("learn cpp 23");
    REQUIRE(result.has_value());
    CHECK(result.value() == 1);

    result = tm.add_task("learn cpp 23");
    REQUIRE(result.has_value());
    CHECK(result.value() == 2);

    result = tm.add_task("learn cpp 23");
    REQUIRE(result.has_value());
    CHECK(result.value() == 3);
}

TEST_CASE("Get existing task") {
    TaskManager tm = TaskManager();

    const auto add_result = tm.add_task("learn cpp 23");
    const Task *task = tm.get_task(0);

    REQUIRE(task->id == 0);
}

TEST_CASE("Get nonexistent task") {
    TaskManager tm = TaskManager();

    const auto add_result = tm.add_task("learn cpp 23");
    const Task *task = tm.get_task(2);

    REQUIRE(task == nullptr);
}

TEST_CASE("Complete existing task") {
    TaskManager tm = TaskManager();

    const auto add_result = tm.add_task("learn cpp 23");

    const auto complet_result = tm.complete_task(add_result.value());
    const Task *task = tm.get_task(0);

    REQUIRE(task->completed == true);
}

// TEST_CASE("Remove existing task") {
//     TaskManager tm = TaskManager();
//
//     const auto add_result = tm.add_task("learn cpp 23");
//
//     const auto remove_result = tm.remove_task(0);
//
//     REQUIRE(remove_result.error() == "");
//     REQUIRE(remove_result.has_value() == true);
// }

TEST_CASE("Remove existing task", "[TaskManager]") {
    TaskManager task_manager;

    auto add_result = task_manager.add_task("Test task");

    REQUIRE(add_result.has_value());

    auto remove_result = task_manager.remove_task(add_result.value());

    REQUIRE(remove_result.error() == "");
}

TEST_CASE("Remove nonexistent task") {
    TaskManager tm = TaskManager();

    const auto add_result = tm.add_task("learn cpp 23");

    const auto remove_result = tm.remove_task(1);

    REQUIRE(remove_result.error() == "Task not found");
    REQUIRE(remove_result.has_value() == false);
}
