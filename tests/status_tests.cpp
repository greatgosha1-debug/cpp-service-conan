#include "service_status/status.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

}  // namespace

int main() {
    try {
        using portfolio::service_status::State;
        using portfolio::service_status::Status;

        require(portfolio::service_status::to_string(State::starting) == "starting", "starting state mismatch");
        require(portfolio::service_status::to_string(State::ready) == "ready", "ready state mismatch");
        require(portfolio::service_status::to_string(State::degraded) == "degraded", "degraded state mismatch");

        const Status status{"sample-service", State::ready, "offline Conan package demo"};
        require(
            portfolio::service_status::format(status) ==
                "service=sample-service state=ready detail=offline Conan package demo",
            "formatted status mismatch");

        bool rejected_empty_name = false;
        try {
            portfolio::service_status::format(Status{"", State::ready, "invalid"});
        } catch (const std::invalid_argument&) {
            rejected_empty_name = true;
        }
        require(rejected_empty_name, "empty service name should be rejected");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    std::cout << "service_status_tests passed\n";
    return 0;
}

