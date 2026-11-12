cmake_minimum_required(VERSION 3.28)

set(CMAKE_CXX_STANDARD 23)

#if using directly, copy the following files into this directory:
# -conanfile.py
# -CMakePresets.json
# -CMakeUserPresets.json
set ( fittrack_BASE_TEST_FILES
        src/Tests/UnitTests.cpp
        src/Tests/UnitTests.h
        src/Tests/UITests.cpp
        src/Tests/UITests.h
)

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
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui SvgWidgets Network Test)

qt_standard_project_setup()

qt_add_executable(fittrack_frontend
        src/frontend.cpp

        src/App.cpp
        src/App.h

        ../shared/src/Enums.h

        ../shared/src/Structs/User.cpp
        ../shared/src/Structs/User.h

        src/Util/HttpUtil.cpp
        src/Util/HttpUtil.h

        src/Util/JS.h

        src/Util/JsonUtil.cpp
        src/Util/JsonUtil.h

        src/Modules/ModuleController.cpp
        src/Modules/ModuleController.h

        src/Modules/AccountModule.cpp
        src/Modules/AccountModule.h

        src/UI/MainPage/MainPageWidget.h
        src/UI/MainPage/MainPageWidget.cpp

        src/frontend_files/mainwindow.cpp
        src/frontend_files/mainwindow.h

        src/frontend_files/loginwindow.cpp
        src/frontend_files/loginwindow.h
        src/frontend_files/loginwindow.ui

        src/frontend_files/user_registration.cpp
        src/frontend_files/user_registration.h
        src/frontend_files/user_registration.ui
        src/UI/HomePage/homepage.cpp
        src/UI/HomePage/homepage.h
        src/UI/HomePage/homepage.ui
        src/UI/EquipmentPage/equipmentpage.cpp
        src/UI/EquipmentPage/equipmentpage.h
        src/UI/EquipmentPage/equipmentpage.ui
        src/UI/EquipmentPage/equipmentitem.cpp
        src/UI/EquipmentPage/equipmentitem.h
        src/UI/EquipmentPage/equipmentitem.ui
        src/UI/MenuBar/menubar.cpp
        src/UI/MenuBar/menubar.h
        src/UI/MenuBar/menubar.ui
        ../shared/src/Structs/Equipment.cpp
        ../shared/src/Structs/Equipment.h
        ../shared/src/Util.cpp
        ../shared/src/Util.h
        src/Util/DataTypeUtil.cpp
        src/Util/DataTypeUtil.h

        src/UI/MenuEnum.h
        src/Modules/EquipmentModule.cpp
        src/Modules/EquipmentModule.h

        src/frontend_files/resume_workout.cpp
        src/frontend_files/resume_workout.h
        src/frontend_files/resume_workout.h
        src/frontend_files/resume_workout.ui

        src/frontend_files/resume_workout.cpp
        "src/UI/AccountPage & Subsequent Dialogs/account_page.cpp"
        "src/UI/AccountPage & Subsequent Dialogs/account_page.h"
        "src/UI/AccountPage & Subsequent Dialogs/account_page.ui"
        "src/UI/AccountPage & Subsequent Dialogs/Password Dialog/account_password.cpp"
        "src/UI/AccountPage & Subsequent Dialogs/Password Dialog/account_password.h"
        "src/UI/AccountPage & Subsequent Dialogs/Password Dialog/account_password.ui"
        "src/UI/AccountPage & Subsequent Dialogs/DelAccount Dialog/deleteaccount_page.cpp"
        "src/UI/AccountPage & Subsequent Dialogs/DelAccount Dialog/deleteaccount_page.h"
        "src/UI/AccountPage & Subsequent Dialogs/DelAccount Dialog/deleteaccount_page.ui"
        "src/UI/AccountPage & Subsequent Dialogs/Change Org_User Name/changeorg.cpp"
        "src/UI/AccountPage & Subsequent Dialogs/Change Org_User Name/changeorg.h"
        "src/UI/AccountPage & Subsequent Dialogs/Change Org_User Name/changeorg.cpp"
        "src/UI/AccountPage & Subsequent Dialogs/Password Dialog/account_password.cpp"
        "src/UI/AccountPage & Subsequent Dialogs/DelAccount Dialog/deleteaccount_page.h"
        "src/UI/AccountPage & Subsequent Dialogs/DelAccount Dialog/deleteaccount_page.cpp"
        "src/UI/AccountPage & Subsequent Dialogs/account_page.cpp"

)

target_link_libraries(fittrack_frontend
        PRIVATE
        Qt6::Core
        Qt6::Widgets
        Qt6::Gui
        Qt6::SvgWidgets
        Qt6::Network
        Qt6::Test
)

set_target_properties(
        fittrack_frontend
        PROPERTIES VERIFY_INTERFACE_HEADER_SETS ${PROJECT_IS_TOP_LEVEL}
)
