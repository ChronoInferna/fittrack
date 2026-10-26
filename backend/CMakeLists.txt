cmake_minimum_required(VERSION 3.28)

set(CMAKE_CXX_STANDARD 23)

#if using directly, copy the following files into this directory:
# -conanfile.py
# -CMakePresets.json
# -CMakeUserPresets.json

cmake_path(GET CMAKE_CURRENT_SOURCE_DIR PARENT_PATH PARENT_DIR)
set(CMAKE_PROJECT_TOP_LEVEL_INCLUDES "${PARENT_DIR}/conan_provider.cmake")

set(fittrack_SHARED_SRC "${PARENT_DIR}/shared")

message("Building Backend!")

project(
        fittrack_backend
        LANGUAGES CXX
        VERSION 0.1.0
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

add_executable(fittrack_backend
        src/backend.cpp

        ../shared/src/Structs/User.cpp
        ../shared/src/Structs/User.h

        ../shared/src/Enums.h

        src/Util/RequestLogger.cpp
        src/Util/RequestLogger.h

        src/Util/JsonUtil.cpp
        src/Util/JsonUtil.h

        src/Util/JsonUtil.cpp
        src/Util/JsonUtil.h

        src/Api/UserApi.cpp
        src/Api/UserApi.hpp
        src/Util/HttpUtils.cpp
        src/Util/HttpUtils.h
)

find_package(libpqxx)
find_package(Drogon)
target_link_libraries(fittrack_backend
        PRIVATE
        Drogon::Drogon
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
