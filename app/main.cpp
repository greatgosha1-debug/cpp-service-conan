#include "service_status/status.hpp"

#include <iostream>

int main() {
    const portfolio::service_status::Status status{
        "sample-service",
        portfolio::service_status::State::ready,
        "offline Conan package demo",
    };
    std::cout << portfolio::service_status::format(status) << '\n';
    return 0;
}

