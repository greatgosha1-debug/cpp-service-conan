cmake_minimum_required(VERSION 3.20)
project(cpp-service-conan-test-package LANGUAGES CXX)

find_package(cpp_service_conan CONFIG REQUIRED)

add_executable(package_example src/example.cpp)
target_compile_features(package_example PRIVATE cxx_std_17)
target_link_libraries(package_example PRIVATE cpp_service_conan::service_status)

