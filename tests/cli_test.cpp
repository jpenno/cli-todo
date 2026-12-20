#include "cli.hpp"
#include "task_manager.hpp"

#include <catch2/catch_test_macros.hpp>
#include <format>
#include <sstream>
#include <string>

TEST_CASE("CLI rejects unknown commands", "[cli]") {
    TaskManager task_manager;
    std::ostringstream output;

    Cli cli{task_manager, output};

    Command command{
        .name = "invalid",
        .arguments = {},
    };

    const auto result = cli.execute(command);

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == "Unknown command: invalid");
}

TEST_CASE("CLI can add a task", "[cli][add]") {
    TaskManager task_manager;
    std::ostringstream output;
    Cli cli{task_manager, output};

    SECTION("Successfully adds a task") {
        const Command command{
            .name = "add",
            .arguments = {"Learn C++23"},
        };

        const auto result = cli.execute(command);

        REQUIRE(result.has_value());

        const auto &tasks = task_manager.get_tasks();

        REQUIRE(tasks.size() == 1);

        CHECK(tasks[0].id == 0);
        CHECK(tasks[0].description == "Learn C++23");
        CHECK(tasks[0].completed == false);
    }

    SECTION("Rejects an empty description") {
        const Command command{
            .name = "add",
            .arguments = {""},
        };

        const auto result = cli.execute(command);

        CHECK_FALSE(result.has_value());
        CHECK(task_manager.get_tasks().empty());
    }
}

TEST_CASE("CLI List no tasks", "[cli][list]") {
    TaskManager task_manager;
    std::ostringstream output;

    Cli cli{task_manager, output};

    const Command command{
        .name = "list",
        .arguments = {},
    };

    const auto result = cli.execute(command);

    REQUIRE(result.has_value());

    CHECK(output.str() == "No tasks found.\n");
}

TEST_CASE("CLI list tasks", "[cli][list]") {
    TaskManager task_manager;
    std::ostringstream output;

    Cli cli{task_manager, output};

    REQUIRE(task_manager.add_task("Learn C++23").has_value());

    const Command command{
        .name = "list",
        .arguments = {},
    };

    const auto result = cli.execute(command);

    REQUIRE(result.has_value());

    const auto actual = output.str();

    CHECK(actual.find("ID") != std::string::npos);
    CHECK(actual.find("STATUS") != std::string::npos);
    CHECK(actual.find("DESCRIPTION") != std::string::npos);

    CHECK(actual.find("Learn C++23") != std::string::npos);
    CHECK(actual.find("Pending") != std::string::npos);
}

TEST_CASE("CLI displays completed tasks", "[cli][list]") {
    TaskManager task_manager;
    std::ostringstream output;

    Cli cli{task_manager, output};

    const auto task_id = task_manager.add_task("Learn C++23");

    REQUIRE(task_id.has_value());
    REQUIRE(task_manager.complete_task(*task_id).has_value());

    const Command command{
        .name = "list",
        .arguments = {},
    };

    const auto result = cli.execute(command);

    REQUIRE(result.has_value());

    CHECK(output.str().find("Completed") != std::string::npos);
}

TEST_CASE("CLI complete a task", "[cli][complete]") {
    TaskManager task_manager;
    std::ostringstream output;

    Cli cli{task_manager, output};

    const auto task_id = task_manager.add_task("Buy groceries");
    REQUIRE(task_id.has_value());

    Command command{
        .name = "complete",
        .arguments = {std::to_string(*task_id)},
    };

    const auto result = cli.execute(command);

    REQUIRE(result.has_value());
    REQUIRE(task_manager.get_task(*task_id)->completed);
    REQUIRE(output.str() == std::format("Task completed: {}\n", *task_id));
}

TEST_CASE("CLI Complete nonexistent task", "[cli][complete]") {
    TaskManager task_manager;
    std::ostringstream output;

    Cli cli{task_manager, output};

    Command command{
        .name = "complete",
        .arguments = {"5"},
    };

    auto result = cli.execute(command);

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == "Task not found: 5");
}

TEST_CASE("CLI Complete without ID", "[cli][complete]") {
    TaskManager task_manager;
    std::ostringstream output;

    Cli cli{task_manager, output};

    Command command{
        .name = "complete",
        .arguments = {},
    };

    auto result = cli.execute(command);

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == "need an ID");
}

TEST_CASE("CLI Complete with invalid ID", "[cli][complete]") {
    TaskManager task_manager;
    std::ostringstream output;

    Cli cli{task_manager, output};

    Command command{
        .name = "complete",
        .arguments = {"a"},
    };

    auto result = cli.execute(command);

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == "Invalid task ID: a");
}

TEST_CASE("CLI Complete already completed task", "[cli][complete]") {
    TaskManager task_manager;
    std::ostringstream output;

    Cli cli{task_manager, output};

    const auto task_id = task_manager.add_task("Buy groceries");
    REQUIRE(task_id.has_value());

    REQUIRE(task_manager.complete_task(*task_id).has_value());

    Command command{
        .name = "complete",
        .arguments = {std::to_string(*task_id)},
    };

    const auto result = cli.execute(command);

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == std::format("Task already completed: {}", *task_id));

    CHECK(task_manager.get_task(*task_id)->completed);
}

TEST_CASE("CLI remove a task", "[cli][remove]") {
    TaskManager task_manager;
    std::ostringstream output;

    Cli cli{task_manager, output};

    const auto add_result = task_manager.add_task("Learn C++");
    REQUIRE(add_result.has_value());

    Command command{
        .name = "remove",
        .arguments = {std::to_string(*add_result)},
    };

    const auto result = cli.execute(command);

    REQUIRE(result.has_value());

    CHECK(task_manager.get_task(*add_result) == nullptr);
    CHECK(task_manager.get_tasks().empty());

    CHECK(output.str() == "Task removed: 0\n");
}

TEST_CASE("CLI remove a nonexistent task", "[cli][remove]") {
    TaskManager task_manager;
    std::ostringstream output;

    Cli cli{task_manager, output};

    Command command{
        .name = "remove",
        .arguments = {"6"},
    };

    const auto result = cli.execute(command);

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == "Task not found: 6");
}

TEST_CASE("CLI remove without ID", "[cli][remove]") {
    TaskManager task_manager;
    std::ostringstream output;

    Cli cli{task_manager, output};

    Command command{
        .name = "remove",
        .arguments = {},
    };

    auto result = cli.execute(command);

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == "need an ID");
}

TEST_CASE("CLI remove with invalid ID", "[cli][remove]") {
    TaskManager task_manager;
    std::ostringstream output;

    Cli cli{task_manager, output};

    Command command{
        .name = "remove",
        .arguments = {"a"},
    };

    auto result = cli.execute(command);

    REQUIRE_FALSE(result.has_value());
    CHECK(result.error() == "Invalid task ID: a");
}
