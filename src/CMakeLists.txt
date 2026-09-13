file(GLOB_RECURSE DASHBOARD_CORE_SOURCES CONFIGURE_DEPENDS
        "models/*.cpp" "models/*.h"
        "mqtt/*.cpp" "mqtt/*.h"
        "env/*.cpp" "env/*.h"
        "restapi/*.cpp" "restapi/*.h"
        "history/*.cpp" "history/*.h"
)

add_library(dashboard_core STATIC ${DASHBOARD_CORE_SOURCES})
target_include_directories(dashboard_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(dashboard_core PUBLIC Qt6::Core Qt6::Network PkgConfig::Mosquitto)

set_source_files_properties(Theme.qml PROPERTIES QT_QML_SINGLETON_TYPE true)

qt_add_qml_module(dashboard_app_module
        URI Airlog.Dashboard
        VERSION 1.0
        OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml/Airlog/Dashboard
        QML_FILES
        Theme.qml
        StatusPill.qml
        ClimateStationTile.qml
        TopBar.qml
        DashboardPage.qml
        ChartHoverOverlay.qml
        ClimateHistoryPage.qml
        Main.qml
)

target_link_libraries(dashboard_app_module PRIVATE Qt6::Quick Qt6::QuickControls2 Qt6::ChartsQml dashboard_core)

add_executable(dashboard_app app/main.cpp)
target_link_libraries(dashboard_app PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Qml
        Qt6::Quick
        Qt6::Widgets
        dashboard_core
)

target_link_libraries(dashboard_app PRIVATE
        -Wl,--no-as-needed dashboard_app_module -Wl,--as-needed
)

install(TARGETS dashboard_app dashboard_app_module
        RUNTIME DESTINATION bin
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
)
