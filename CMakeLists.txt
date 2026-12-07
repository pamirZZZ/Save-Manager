cmake_minimum_required(VERSION 3.21)
project(SaveManager VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

option(SAVEMANAGER_STATIC "Link against a static Qt build" OFF)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network)

configure_file(app.rc.in ${CMAKE_BINARY_DIR}/app.rc @ONLY)

set(SOURCES
    ${CMAKE_BINARY_DIR}/app.rc
    resources.qrc
    src/main.cpp
    src/Util.cpp
    src/SimpleIni.cpp
    src/Config.cpp
    src/I18n.cpp
    src/AskDialog.cpp
    src/BackupManager.cpp
    src/Scheduler.cpp
    src/TrayIcon.cpp
    src/MainWindow.cpp
    src/FirstRunWizard.cpp
    src/PropertiesDialog.cpp
    src/DetailsDialog.cpp
    src/SettingsDialog.cpp
)

qt_add_executable(SaveManager WIN32 ${SOURCES})
target_include_directories(SaveManager PRIVATE src)

target_link_libraries(SaveManager PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
)

if(SAVEMANAGER_STATIC)
    # 静态链接 MSVC 运行库（与 -static-runtime 的 Qt 匹配）
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    target_link_libraries(SaveManager PRIVATE
        Qt6::QWindowsIntegrationPlugin
        Qt6::QModernWindowsStylePlugin
        Qt6::QICOPlugin
        Qt6::QJpegPlugin
        Qt6::QGifPlugin
    )
endif()

if(WIN32)
    target_link_libraries(SaveManager PRIVATE shell32 ole32)
endif()

if(MSVC)
    target_compile_options(SaveManager PRIVATE /utf-8)
endif()
