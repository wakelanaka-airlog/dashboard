qt_add_executable(dashboard_qml_tests runner.cpp)

target_link_libraries(dashboard_qml_tests PRIVATE Qt6::QuickTest Qt6::Widgets)
target_compile_definitions(dashboard_qml_tests PRIVATE
        QUICK_TEST_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)

add_dependencies(dashboard_qml_tests dashboard_app_moduleplugin)

add_test(NAME dashboard_qml_tests COMMAND dashboard_qml_tests -input ${CMAKE_CURRENT_SOURCE_DIR})
set_tests_properties(dashboard_qml_tests PROPERTIES
        ENVIRONMENT "QML_IMPORT_PATH=${CMAKE_BINARY_DIR}/qml;QT_QPA_PLATFORM=offscreen"
)
