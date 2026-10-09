cmake_minimum_required(VERSION 3.28)

set(CMAKE_CXX_STANDARD 23)

# Compilation options
# Enable the option for the build you are making.

option( fittrack_BUILD_BACKEND
        "Build the backend. Values: { ON, OFF }."
        OFF
)
option( fittrack_BUILD_FRONTEND
        "Build the frontend. Expects an emscripten build environment. Values: { ON, OFF }."
        OFF
)
option(
        fittrack_BUILD_TESTS
        "Enable building tests and test infrastructure. Default: ${PROJECT_IS_TOP_LEVEL}. Values: { ON, OFF }."
        ${PROJECT_IS_TOP_LEVEL}
)

if (fittrack_BUILD_BACKEND)

    project(
        fittrack_backend
        LANGUAGES CXX
        VERSION 0.1.0
    )

    include(GNUInstallDirs)
    include(CMakePackageConfigHelpers)

    add_executable(fittrack_backend
            src/fittrack/backend/backend.cpp
    )

    find_package(libpqxx)
    target_link_libraries(fittrack_backend
            PRIVATE
            libpqxx::pqxx
    )

    #[[
    target_sources(
        fittrack_backend
        PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${CMAKE_CURRENT_BINARY_DIR}/include"
    )
    #]]

    set_target_properties(
            fittrack_backend
        PROPERTIES VERIFY_INTERFACE_HEADER_SETS ${PROJECT_IS_TOP_LEVEL}
    )

    #add_subdirectory(include/fittrack)
    #if(fittrack_BUILD_TESTS)
    #    enable_testing()
    #    # add_subdirectory(tests/fittrack)
    #endif()


endif()

if (fittrack_BUILD_FRONTEND)
    include(src/fittrack/frontend/frontend.cmake)
endif()
