#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>

#include "models/HumidityThresholds.h"

// Exposes models/HumidityThresholds.h to QML as the `HumidityThresholds`
// singleton.
class HumidityThresholdsQml : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(HumidityThresholds)
    QML_SINGLETON
    Q_PROPERTY(int dryPct READ dryPct CONSTANT)
    Q_PROPERTY(int humidPct READ humidPct CONSTANT)

public:
    using QObject::QObject;

    static int dryPct() { return HumidityThresholds::kDryPct; }
    static int humidPct() { return HumidityThresholds::kHumidPct; }
};
