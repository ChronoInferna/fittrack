cmake_minimum_required(VERSION 3.28)

set(CMAKE_CXX_STANDARD 23)

#if using directly, copy the following files into this directory:
# -conanfile.py
# -CMakePresets.json
# -CMakeUserPresets.json

cmake_path(GET CMAKE_CURRENT_SOURCE_DIR PARENT_PATH PARENT_DIR)
set(CMAKE_PROJECT_TOP_LEVEL_INCLUDES "${PARENT_DIR}/conan_provider.cmake")

set(fittrack_SHARED_SRC "${PARENT_DIR}/shared")

message("Building Frontend!")

project(
        fittrack_frontend
        LANGUAGES CXX
        VERSION 0.1.0
)

#Emsdk doesn't need to be imported
#Qt probably does that on its own
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui)

qt_standard_project_setup()

qt_add_executable(fittrack_frontend
        src/frontend.cpp
        src/AppWidget.cpp
        src/AppWidget.h
)

target_link_libraries(fittrack_frontend
        PRIVATE
        Qt6::Core
        Qt6::Widgets
        Qt6::Gui
)

set_target_properties(
        fittrack_frontend
        PROPERTIES VERIFY_INTERFACE_HEADER_SETS ${PROJECT_IS_TOP_LEVEL}
)