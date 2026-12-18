#include "cli.hpp"
#include "task.hpp"
#include "task_manager.hpp"

#include <cstdlib>
#include <print>
#include <type_traits>

int main(int argc, char *argv[]) {
    auto command = parse_arguments(argc, argv);

    if (!command) {
        std::println(stderr, "Error: {}", command.error());
        return 1;
    }

    TaskManager task_manager{};

    if (command->name == "add") {
        const auto add_result = task_manager.add_task(command->arguments.front());
        if (!add_result) {
            std::println(stderr, "Error: {}", add_result.error());
        }
    } else if (command->name == "list") {
        std::println("Tasks");
        const auto tasks = task_manager.get_tasks();

        for (const auto &task : tasks) {
            std::println("Task");
            std::println("Id: {}", task.id);
            std::println("Description: {}", task.description);
            std::println("created at: {}", task.created_at);
        }
    } else if (command->name == "complete") {
        const Task::id_type task_id = (Task::id_type)std::stoi(command->arguments.front());
        Task *task = task_manager.get_task(task_id);
        if (!task) {
            std::print(stderr, "Error: task not found");
            return EXIT_FAILURE;
        }

        task->completed = true;
    } else if (command->name == "remove") {
        const Task::id_type task_id = (Task::id_type)std::stoi(command->arguments.front());
        const auto remove_result = task_manager.remove_task(task_id);
        if (!remove_result) {
            std::print(stderr, "Error: {}", remove_result.error());
            return EXIT_FAILURE;
        }
    } else {
        std::println(stderr, "Unknown command: {}", command->name);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
