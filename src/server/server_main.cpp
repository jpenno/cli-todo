#include "server/controller/task_controller.hpp"
#include "storage/sqlite_storage.hpp"
#include "task_manager.hpp"

#include <drogon/drogon.h>

int main() {
    SQLiteStorage storage{"tasks.db"};
    TaskManager task_manager(storage);

    TaskController task_controller(task_manager);
    task_controller.register_routes();

    drogon::app().setUploadPath("./data/uploads").addListener("127.0.0.1", 8080).run();
}
