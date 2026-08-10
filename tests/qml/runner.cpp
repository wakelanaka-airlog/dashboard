#include <QApplication>
#include <QtQuickTest/quicktest.h>

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    QTEST_SET_MAIN_SOURCE_PATH
    return quick_test_main(argc, argv, "dashboard_qml_tests", QUICK_TEST_SOURCE_DIR);
}
