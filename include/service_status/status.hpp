#pragma once

#include <string>
#include <string_view>

namespace portfolio::service_status {

enum class State {
    starting,
    ready,
    degraded,
};

struct Status {
    std::string service;
    State state;
    std::string detail;
};

std::string_view to_string(State state) noexcept;
std::string format(const Status& status);

}  // namespace portfolio::service_status

