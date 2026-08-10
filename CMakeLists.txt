cmake_minimum_required(VERSION 3.21)
project(airlog_dashboard LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Charts ChartsQml Core Gui Network Qml Quick QuickControls2 Test QuickTest
    Widgets)

find_package(PkgConfig REQUIRED)
pkg_check_modules(Mosquitto REQUIRED IMPORTED_TARGET libmosquitto)

qt_standard_project_setup(REQUIRES 6.4)

enable_testing()

add_subdirectory(src)
add_subdirectory(tests)
