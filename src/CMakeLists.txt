include(GNUInstallDirs)

file(GLOB_RECURSE DASHBOARD_CORE_SOURCES CONFIGURE_DEPENDS
    "models/*.cpp"   "models/*.h"
    "mqtt/*.cpp"     "mqtt/*.h"
    "env/*.cpp"      "env/*.h"
    "restapi/*.cpp"  "restapi/*.h"
    "history/*.cpp"  "history/*.h"
    "calibration/*.cpp" "calibration/*.h"
    "outdoor/*.cpp"  "outdoor/*.h"
)

add_library(dashboard_core STATIC ${DASHBOARD_CORE_SOURCES})
target_include_directories(dashboard_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(dashboard_core PUBLIC
    Qt6::Core
    Qt6::Network
    PkgConfig::Mosquitto
)

set_source_files_properties(Theme.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

# The QML module is a static library (+ static plugin) rather than being
# attached to the `airlog` executable directly, so that the Quick Test
# runner (tests/qml) can link and import the very same compiled module.
# Static keeps the deployed artifact a single self-contained binary.
qt_add_qml_module(airlog_qml
    STATIC
    URI Airlog.Dashboard
    VERSION 1.0
    OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml/Airlog/Dashboard
    PLUGIN_TARGET airlog_qmlplugin
    CLASS_NAME AirlogDashboardPlugin
    QML_FILES
        Main.qml
        Theme.qml
        TopBar.qml
        StatusPill.qml
        DashboardPage.qml
        ClimateStationTile.qml
        ClimateHistoryPage.qml
        ChartHoverOverlay.qml
        ChartReferenceLine.qml
        HistoryChart.qml
        RotatedContainer.qml
        CalibrationDialog.qml
        CalibrationBanner.qml
    SOURCES
        qml/Co2ThresholdsQml.h
        qml/HumidityThresholdsQml.h
)

# The generated type registration includes C++ QML types by bare file name.
target_include_directories(airlog_qml PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/qml)

target_link_libraries(airlog_qml PUBLIC
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::ChartsQml
    dashboard_core
)

qt_add_executable(airlog app/main.cpp)

target_link_libraries(airlog PRIVATE
    Qt6::Qml
    Qt6::Quick
    Qt6::Widgets
    airlog_qmlplugin
    dashboard_core
)

install(TARGETS airlog RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
