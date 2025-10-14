cmake_minimum_required(VERSION 3.16)

project(CellularThroughputCalc VERSION 1.5 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Core Gui Widgets REQUIRED)
find_package(Qt6 COMPONENTS OpenGLWidgets REQUIRED)

set(PROJECT_SOURCES
    appconfig.cpp
    calc4gwidget.cpp
    calc5gwidget.cpp
    carrierrow4g.cpp
    carrierrow5g.cpp
    main.cpp
    mainwindow.cpp
    utils.cpp
    appconfig.h
    calc4gwidget.h
    calc5gwidget.h
    carrierrow4g.h
    carrierrow5g.h
    mainwindow.h
    utils.h
)

set(PROJECT_FORMS
    calc4gwidget.ui
    calc5gwidget.ui
    carrierrow4g.ui
    carrierrow5g.ui
    mainwindow.ui
)

set(PROJECT_RESOURCES
    resources.qrc
)

qt_add_executable(CellularThroughputCalc
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
    ${PROJECT_FORMS}
    ${PROJECT_RESOURCES}
)

target_include_directories(CellularThroughputCalc PRIVATE ${PROJECT_SOURCE_DIR})

target_compile_definitions(CellularThroughputCalc PRIVATE QT_DEPRECATED_WARNINGS)

target_link_libraries(CellularThroughputCalc PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::OpenGLWidgets
)

if(WIN32)
    target_sources(CellularThroughputCalc PRIVATE "res/icon.rc")
endif()

if(APPLE)
    set_target_properties(CellularThroughputCalc PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_ICON_FILE "res/icon.icns"
    )
endif()

if(ANDROID)
    set_target_properties(CellularThroughputCalc PROPERTIES
        QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/res/android"
        QT_ANDROID_PACKAGE_NAME "com.pablo.cellcalc"
    )
endif()

if(QNX)
    # qnx: target.path = /tmp/$${TARGET}/bin
    install(TARGETS CellularThroughputCalc DESTINATION "/tmp/${PROJECT_NAME}/bin")
elseif(UNIX AND NOT ANDROID AND NOT APPLE)
    # else: unix:!android: target.path = /opt/$${TARGET}/bin
    install(TARGETS CellularThroughputCalc DESTINATION "/opt/${PROJECT_NAME}/bin")
endif()

qt_finalize_executable(CellularThroughputCalc)
