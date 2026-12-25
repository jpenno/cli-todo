#pragma once

#include "task_manager.hpp"

#include <drogon/drogon.h>

class TaskController {
  public:
    explicit TaskController(TaskManager &task_manager);

    void register_routes();

  private:
    void register_get_tasks();
    void register_get_task();
    void register_post_tasks();
    void register_complete_task();
    void register_delete_task();

    TaskManager &m_task_manager;
};
