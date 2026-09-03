cmake_minimum_required(VERSION 3.28)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

project(
    fittrack
    DESCRIPTION
        "" # TODO
    LANGUAGES CXX
    VERSION 0.1.0
)

# Tests
option(
    fittrack_BUILD_TESTS
    "Enable building tests and test infrastructure. Default: ${PROJECT_IS_TOP_LEVEL}. Values: { ON, OFF }."
    ${PROJECT_IS_TOP_LEVEL}
)

add_executable(fittrack STATIC)

target_sources(
    fittrack
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS
                "${CMAKE_CURRENT_SOURCE_DIR}/include"
                "${CMAKE_CURRENT_BINARY_DIR}/include"
)

target_link_libraries(
)

set_target_properties(
    fittrack
    PROPERTIES VERIFY_INTERFACE_HEADER_SETS ${PROJECT_IS_TOP_LEVEL}
)

add_subdirectory(include/fittrack)
if(fittrack_BUILD_TESTS)
    enable_testing()
    # add_subdirectory(tests/fittrack)
endif()
