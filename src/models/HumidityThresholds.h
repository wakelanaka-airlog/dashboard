#pragma once

// Relative humidity levels used across the dashboard - the single source of
// truth. QML reads them through the HumidityThresholds singleton
// (qml/HumidityThresholdsQml.h), which Theme.qml binds to.
namespace HumidityThresholds
{
    // Amber below: dry air.
    constexpr int kDryPct = 30;
    // Amber above: mould risk; the humidity ventilation advice turns on.
    constexpr int kHumidPct = 60;
    // The advice turns off below this (hysteresis, like the CO2 reminder).
    constexpr int kAdviceOffPct = 58;
}
