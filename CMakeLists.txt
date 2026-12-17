cmake_minimum_required(VERSION 3.20)

project(cpp-service-conan VERSION 1.0.0 LANGUAGES CXX)

include(GNUInstallDirs)
include(CTest)

option(
    CPP_SERVICE_CONAN_BUILD_EXAMPLE
    "Build the standalone source-tree example"
    ON
)

add_library(service_status
    src/status.cpp
)
add_library(cpp_service_conan::service_status ALIAS service_status)
target_compile_features(service_status PUBLIC cxx_std_17)
target_include_directories(service_status
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

if(CPP_SERVICE_CONAN_BUILD_EXAMPLE)
    add_executable(service_status_example
        app/main.cpp
    )
    target_link_libraries(service_status_example PRIVATE cpp_service_conan::service_status)
endif()

function(enable_strict_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive-)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

enable_strict_warnings(service_status)
if(CPP_SERVICE_CONAN_BUILD_EXAMPLE)
    enable_strict_warnings(service_status_example)
endif()

if(BUILD_TESTING)
    add_executable(service_status_tests
        tests/status_tests.cpp
    )
    target_link_libraries(service_status_tests PRIVATE cpp_service_conan::service_status)
    enable_strict_warnings(service_status_tests)
    add_test(NAME service_status_tests COMMAND service_status_tests)
endif()

install(
    TARGETS service_status
    EXPORT cpp_service_conan_targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

