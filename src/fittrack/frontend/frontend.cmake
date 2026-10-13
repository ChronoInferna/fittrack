#this replaces CMakeLists.txt and qds.cmake
#paths have to be relative to the project folder
#since qds.cmake uses paths relative to this folder, and it is auto-generated, it shouldn't be used

#option(LINK_INSIGHT "Link Qt Insight Tracker library" ON) #this is telemetry lol
option(BUILD_QDS_COMPONENTS "Build design studio components" ON)

project(fittrack_frontend LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(QT_QML_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml)
set(QML_IMPORT_PATH ${QT_QML_OUTPUT_DIRECTORY}
    CACHE STRING "Import paths for Qt Creator's code model"
    FORCE
)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Qml Quick QuickTimeline ShaderTools)
qt_standard_project_setup()



qt_add_executable(${CMAKE_PROJECT_NAME})

target_sources(${CMAKE_PROJECT_NAME} PRIVATE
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
qt_add_resources(${CMAKE_PROJECT_NAME} "configuration"
    PREFIX "/"
    FILES
        src/fittrack/frontend/qtquickcontrols2.conf)


if (BUILD_QDS_COMPONENTS)
    include(qmlcomponents OPTIONAL)
endif()

if (LINK_INSIGHT)
    include(insight OPTIONAL)
endif ()

include(GNUInstallDirs)
install(TARGETS ${CMAKE_PROJECT_NAME}
  BUNDLE DESTINATION .
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
