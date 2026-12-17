#include "service_status/status.hpp"

#include <stdexcept>

namespace portfolio::service_status {

std::string_view to_string(State state) noexcept {
    switch (state) {
        case State::starting:
            return "starting";
        case State::ready:
            return "ready";
        case State::degraded:
            return "degraded";
    }
    return "unknown";
}

std::string format(const Status& status) {
    if (status.service.empty()) {
        throw std::invalid_argument("service name must not be empty");
    }

    std::string output = "service=" + status.service + " state=" + std::string(to_string(status.state));
    if (!status.detail.empty()) {
        output += " detail=" + status.detail;
    }
    return output;
}

}  // namespace portfolio::service_status

