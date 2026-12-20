qt_add_executable(dashboard_qml_tests runner.cpp)

target_link_libraries(dashboard_qml_tests PRIVATE
    Qt6::Qml
    Qt6::QuickTest
    Qt6::Widgets
    airlog_qmlplugin
)
# For app/TouchInput.h - the runner applies the same touch tuning as the app.
target_include_directories(dashboard_qml_tests PRIVATE ${PROJECT_SOURCE_DIR}/src)
target_compile_definitions(dashboard_qml_tests PRIVATE
    QUICK_TEST_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)

add_test(NAME dashboard_qml_tests COMMAND dashboard_qml_tests -input ${CMAKE_CURRENT_SOURCE_DIR})
set_tests_properties(dashboard_qml_tests PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)
