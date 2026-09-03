cmake_minimum_required(VERSION 3.28)

set(CMAKE_CXX_STANDARD 26)

#Compilation options
#While emscripten can detect some compilers, emscripten isn't one of them
#This is my current solution. Enable the one you are building.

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
        DESCRIPTION
            "" # TODO
        LANGUAGES CXX
        VERSION 0.1.0
    )

    include(GNUInstallDirs)
    include(CMakePackageConfigHelpers)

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

    add_executable(fittrack_backend
            src/fittrack/backend/backend.cpp
    )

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

    project(
            fittrack_frontend
            DESCRIPTION
            "" # TODO
            LANGUAGES CXX
            VERSION 0.1.0
    )

    #emscripten automatically generates an html page if the output is set to .html
    #TODO create a webpage that doesn't have the emscripten watermark
    set(CMAKE_EXECUTABLE_SUFFIX ".html")

    add_executable(fittrack_frontend
            src/fittrack/frontend/frontend.cpp
    )


    set_target_properties(
            fittrack_frontend
            PROPERTIES VERIFY_INTERFACE_HEADER_SETS ${PROJECT_IS_TOP_LEVEL}
    )
endif()