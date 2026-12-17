#include "service_status/status.hpp"

#include <iostream>
#include <string>

int main() {
    const portfolio::service_status::Status status{
        "package-consumer",
        portfolio::service_status::State::ready,
        "local test_package",
    };
    const std::string expected = "service=package-consumer state=ready detail=local test_package";
    const auto actual = portfolio::service_status::format(status);
    std::cout << actual << '\n';
    return actual == expected ? 0 : 1;
}

