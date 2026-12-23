#pragma once

// CO2 levels used across the dashboard - the single source of truth.
// QML reads them through the Co2Thresholds singleton (qml/Co2ThresholdsQml.h),
// which Theme.qml's co2WarnThreshold/co2AlarmThreshold bind to.
namespace Co2Thresholds
{
    // Amber on tiles/history header, amber reference line, ventilation
    // reminder turns on.
    constexpr int kWarnPpm = 1400;
    // Red on tiles/history header, red reference line, reminder turns urgent.
    constexpr int kAlarmPpm = 2000;
    // Ventilation reminder turns off below this (hysteresis: readings jitter
    // +-10-20 ppm around kWarnPpm).
    constexpr int kVentilationOffPpm = 1350;
}
