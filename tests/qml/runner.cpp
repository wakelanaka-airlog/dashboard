#include <QApplication>
#include <QQmlExtensionPlugin>
#include <QtQuickTest/quicktest.h>

#include "app/TouchInput.h"

// Airlog.Dashboard is a static QML module (see src/CMakeLists.txt) - its
// plugin has to be imported explicitly so `import Airlog.Dashboard` resolves.
Q_IMPORT_QML_PLUGIN(AirlogDashboardPlugin)

// Hand-written main() instead of QUICK_TEST_MAIN: Qt6::Charts needs a real
// QApplication (see dashboard/CLAUDE.md, "Qt6::Charts and QApplication").
int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    TouchInput::apply();
    QTEST_SET_MAIN_SOURCE_PATH
    return quick_test_main(argc, argv, "dashboard_qml_tests", QUICK_TEST_SOURCE_DIR);
}
