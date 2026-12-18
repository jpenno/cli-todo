#pragma once

#include <chrono>
#include <cstdint>
#include <string>

struct Task {
    using id_type = std::uint64_t;
    using time_point = std::chrono::system_clock::time_point;

    id_type id;
    std::string description;
    bool completed = false;
    time_point created_at;
};
