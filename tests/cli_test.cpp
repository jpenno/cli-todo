#include "cli.hpp"
#include "task_manager.hpp"

#include <catch2/catch_test_macros.hpp>
#include <print>
#include <sstream>
#include <string>

TEST_CASE("CLI can add a taks", "[cli][add]") {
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

TEST_CASE("CLI List no tasks", "[cli]") {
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

TEST_CASE("CLI list tasks", "[cli]") {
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
    std::println("test output: \n{}", actual);

    CHECK(actual.find("ID") != std::string::npos);
    CHECK(actual.find("STATUS") != std::string::npos);
    CHECK(actual.find("DESCRIPTION") != std::string::npos);

    CHECK(actual.find("Learn C++23") != std::string::npos);
    CHECK(actual.find("Pending") != std::string::npos);
}

TEST_CASE("CLI displays completed tasks", "[cli]") {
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
