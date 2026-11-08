cmake_minimum_required(VERSION 3.28)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
# Compilation options
# Enable the option for the build you are making.

option(fittrack_BUILD_BACKEND
    "Build the backend.
    Values: { ON, OFF }."
    OFF
)
option(fittrack_BUILD_FRONTEND
    "Build the frontend.
    Expects an emscripten build environment.
    Values: { ON, OFF }."
    OFF
)
option(
    fittrack_BUILD_BACKEND_TESTS
    "Enable building tests and test infrastructure.
    Default: ${PROJECT_IS_TOP_LEVEL}.
    Values: { ON, OFF }."
    ${PROJECT_IS_TOP_LEVEL}
)

set(CMAKE_PROJECT_TOP_LEVEL_INCLUDES "conan_provider.cmake")

project(
        fittrack
)

if (fittrack_BUILD_BACKEND)
    if (fittrack_BUILD_BACKEND_TESTS)
        enable_testing()
    endif()
    add_subdirectory(backend)
endif()

if (fittrack_BUILD_FRONTEND)
    add_subdirectory(frontend)
endif()
