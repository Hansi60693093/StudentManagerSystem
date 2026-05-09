cmake_minimum_required(VERSION 3.19)
project(project1_StudentManagerSystem LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Sql Charts)

qt_standard_project_setup()

qt_add_executable(project1_StudentManagerSystem
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    res.qrc
    databasemanager.h databasemanager.cpp
    studentinfowidget.h studentinfowidget.cpp studentinfowidget.ui
    tableDelegates.h
    README.md
    schedulewidget.h schedulewidget.cpp schedulewidget.ui
    financialwidget.h financialwidget.cpp financialwidget.ui
    honorwallwidget.h honorwallwidget.cpp honorwallwidget.ui
    settings.h settings.cpp
    logindialog.h logindialog.cpp logindialog.ui
    systemsettingswidget.h systemsettingswidget.cpp systemsettingswidget.ui
)

target_link_libraries(project1_StudentManagerSystem
    PRIVATE
        Qt6::Core
        Qt6::Widgets
        Qt6::Sql
        Qt6::Charts
)

include(GNUInstallDirs)

install(TARGETS project1_StudentManagerSystem
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET project1_StudentManagerSystem
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

include_directories(
    ${PROJECT_SOURCE_DIR}
)
