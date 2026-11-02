cmake_minimum_required(VERSION 3.19)
project(frontedn_files LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)

qt_standard_project_setup()

qt_add_executable(frontedn_files
    WIN32 MACOSX_BUNDLE
        main.cpp
        loginwindow.cpp
        loginwindow.h
        resources.qrc
        mainwindow.h mainwindow.cpp mainwindow.ui
        loginwindow.ui
        user_registration.h user_registration.cpp user_registration.ui

)

#qt_add_translations(
#    TARGETS frontedn_files
#    TS_FILES frontedn_files_en_US.ts
#)

target_link_libraries(frontedn_files
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS frontedn_files
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET frontedn_files
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
