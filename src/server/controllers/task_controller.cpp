#include "server/controller/task_controller.hpp"
#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>
#include <drogon/HttpTypes.h>
#include <functional>
#include <print>
#include <string>

TaskController::TaskController(TaskManager &task_manager) : m_task_manager(task_manager) {}

void TaskController::register_routes() {
    register_get_tasks();
    register_get_task();
    register_post_tasks();
    register_complete_task();
    register_delete_task();
}

void TaskController::register_get_tasks() {

    drogon::app().registerHandler(
        "/api/tasks",
        [this](const drogon::HttpRequestPtr &,
               std::function<void(const drogon::HttpResponsePtr &)> &&callback) {
            const auto tasks = m_task_manager.get_tasks();

            if (!tasks) {
                Json::Value error;
                error["error"] = tasks.error();

                auto response = drogon::HttpResponse::newHttpJsonResponse(error);

                response->setStatusCode(drogon::k500InternalServerError);
                callback(response);
                return;
            }

            Json::Value response(Json::arrayValue);

            for (const auto &task : *tasks) {
                Json::Value json_task;

                json_task["id"] = task.id;
                json_task["description"] = task.description;
                json_task["completed"] = task.completed;

                response.append(json_task);
            }

            callback(drogon::HttpResponse::newHttpJsonResponse(response));
        },
        {drogon::Get});
}

void TaskController::register_get_task() {
    drogon::app().registerHandler(
        "/api/tasks/{id}",
        [this](const drogon::HttpRequestPtr &,
               std::function<void(const drogon::HttpResponsePtr &)> &&callback,
               const std::string &id) {
            const auto task_id = Task::id_type{id};

            auto result = m_task_manager.get_task(task_id);

            if (!result) {
                auto response = drogon::HttpResponse::newHttpResponse();
                response->setStatusCode(drogon::k404NotFound);
                callback(response);
                return;
            }

            Json::Value json;
            json["id"] = result->id;
            json["description"] = result->description;
            json["completed"] = result->completed;

            auto response = drogon::HttpResponse::newHttpJsonResponse(json);
            callback(response);
        },
        {drogon::Get});
}

void TaskController::register_post_tasks() {
    drogon::app().registerHandler(
        "/api/tasks",
        [this](const drogon::HttpRequestPtr &request,
               std::function<void(const drogon::HttpResponsePtr &)> &&callback) {
            const auto json = request->getJsonObject();

            if (!json || !json->isMember("description") || !(*json)["description"].isString()) {
                Json::Value error;
                error["error"] = "Missing or invalid task description";

                auto response = drogon::HttpResponse::newHttpJsonResponse(error);

                response->setStatusCode(drogon::k400BadRequest);
                callback(response);
                return;
            }

            const auto description = (*json)["description"].asString();

            if (description.empty()) {
                Json::Value error;
                error["error"] = "Description cannot be empty";

                auto response = drogon::HttpResponse::newHttpJsonResponse(error);

                response->setStatusCode(drogon::k400BadRequest);
                callback(response);
                return;
            }

            const auto result = m_task_manager.add_task(description);

            if (!result) {
                Json::Value error;
                error["error"] = result.error();

                auto response = drogon::HttpResponse::newHttpJsonResponse(error);

                response->setStatusCode(drogon::k500InternalServerError);
                callback(response);
                return;
            }

            Json::Value response;
            response["id"] = *result;
            response["description"] = description;
            response["completed"] = false;

            auto http_response = drogon::HttpResponse::newHttpJsonResponse(response);

            http_response->setStatusCode(drogon::k201Created);
            callback(http_response);
        },
        {drogon::Post});
}

void TaskController::register_complete_task() {
    drogon::app().registerHandler(
        "/api/tasks/complete/{id}",
        [this](const drogon::HttpRequestPtr &,
               std::function<void(const drogon::HttpResponsePtr &)> &&callback,
               const std::string &id) {
            const auto task_id = Task::id_type{id};

            auto result = m_task_manager.complete_task(task_id);

            if (!result) {
                auto response = drogon::HttpResponse::newHttpResponse();
                response->setStatusCode(drogon::k404NotFound);
                std::println("{}", result.error());
                callback(response);
                return;
            }

            Json::Value json;
            json["messge"] = "Task completed";
            json["id"] = id;

            auto response = drogon::HttpResponse::newHttpJsonResponse(json);
            callback(response);
        },
        {drogon::Put});
}

void TaskController::register_delete_task() {
    drogon::app().registerHandler(
        "/api/tasks/{id}",
        [this](const drogon::HttpRequestPtr &,
               std::function<void(const drogon::HttpResponsePtr &)> &&callback,
               const std::string &id) {
            const auto task_id = Task::id_type{id};

            auto result = m_task_manager.remove_task(task_id);

            if (!result) {
                auto response = drogon::HttpResponse::newHttpResponse();
                response->setStatusCode(drogon::k404NotFound);
                callback(response);
                return;
            }

            Json::Value json;
            json["messge"] = "Task deleted";
            json["id"] = id;

            auto response = drogon::HttpResponse::newHttpJsonResponse(json);
            callback(response);
        },
        {drogon::Delete});
}
