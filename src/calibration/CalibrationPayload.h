#pragma once

#include <optional>

#include <QByteArray>

#include "CalibrationResult.h"

// Wire format of the air-node calibration command/result - must stay in sync
// with air-node's src/mqtt/CalibrationCommandPayload.* and
// CalibrationResultPayload.*.
namespace CalibrationPayload
{
    // Outdoor air - what the node is calibrated to by default.
    constexpr int kDefaultTargetCo2Ppm = 425;
    // SCD41 specified CO2 accuracy range; the node rejects anything else.
    constexpr int kMinTargetCo2Ppm = 400;
    constexpr int kMaxTargetCo2Ppm = 5000;

    bool isValidTarget(int targetCo2Ppm);

    // Plain decimal ppm, e.g. "425".
    QByteArray commandPayload(int targetCo2Ppm);

    std::optional<CalibrationResult> parseResult(const QByteArray& json);
}
