#pragma once

#include <chrono>
#include <string>
#include <uuid.h>

struct Task {
    using id_type = std::string;
    using time_point = std::chrono::system_clock::time_point;

    id_type id;
    std::string description;
    bool completed = false;
    time_point created_at;
};
