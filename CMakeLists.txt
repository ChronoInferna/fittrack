cmake_minimum_required(VERSION 3.28)

set(CMAKE_CXX_STANDARD 23)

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
    fittrack_BUILD_TESTS
    "Enable building tests and test infrastructure.
    Default: ${PROJECT_IS_TOP_LEVEL}.
    Values: { ON, OFF }."
    ${PROJECT_IS_TOP_LEVEL}
)

set(CMAKE_PROJECT_TOP_LEVEL_INCLUDES "conan_provider.cmake")

project(
        fittrack
        LANGUAGES CXX
        VERSION 0.1.0
)

if (fittrack_BUILD_BACKEND)

    include(GNUInstallDirs)
    include(CMakePackageConfigHelpers)

    add_executable(fittrack_backend
            backend/src/backend.cpp
            backend/src/User.cpp
    )

    find_package(libpqxx)
    find_package(Drogon)
    target_link_libraries(fittrack_backend
        PRIVATE
            Drogon::Drogon
            libpqxx::pqxx
    )

    target_sources(
        fittrack_backend
        PUBLIC
        FILE_SET HEADERS
        BASE_DIRS
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${CMAKE_CURRENT_BINARY_DIR}/include"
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

project(
        fittrack
)

if (fittrack_BUILD_BACKEND)
    add_subdirectory(backend)
endif()

if (fittrack_BUILD_FRONTEND)
    #include(src/fittrack/frontend/frontend.cmake)
    
    project(
            fittrack_frontend
            LANGUAGES CXX
            VERSION 0.1.0
    )

    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTOUIC ON)

    #Emsdk doesn't need to be imported
    #Qt probably does that on its own
    find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui OpenGLWidgets)

    qt_standard_project_setup()

    set ( CMAKE_C_FLAGS "-g" )

    qt_add_executable(fittrack_frontend
        
        src/fittrack/frontend/frontend.cpp
        
        src/fittrack/frontend/UI/MainPage/MainPageWidget.cpp
        src/fittrack/frontend/UI/MainPage/MainPageWidget.h

        src/fittrack/frontend/frontedn_files/mainwindow.cpp
        src/fittrack/frontend/frontedn_files/mainwindow.h
        src/fittrack/frontend/frontedn_files/mainwindow.ui

        src/fittrack/frontend/frontedn_files/loginwindow.cpp
        src/fittrack/frontend/frontedn_files/loginwindow.h
        src/fittrack/frontend/frontedn_files/loginwindow.ui

        src/fittrack/frontend/frontedn_files/user_registration.cpp
        src/fittrack/frontend/frontedn_files/user_registration.h
        src/fittrack/frontend/frontedn_files/user_registration.ui
)

    target_link_libraries(fittrack_frontend
            PRIVATE
            Qt6::Core
            Qt6::Widgets
            Qt6::Gui
            Qt6::OpenGLWidgets
    )

    set_target_properties(
        fittrack_frontend
        PROPERTIES VERIFY_INTERFACE_HEADER_SETS ${PROJECT_IS_TOP_LEVEL}
    )
endif()

