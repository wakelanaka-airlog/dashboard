#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>

#include "models/Co2Thresholds.h"

// Exposes models/Co2Thresholds.h to QML as the `Co2Thresholds` singleton.
class Co2ThresholdsQml : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Co2Thresholds)
    QML_SINGLETON
    Q_PROPERTY(int warnPpm READ warnPpm CONSTANT)
    Q_PROPERTY(int alarmPpm READ alarmPpm CONSTANT)
    Q_PROPERTY(int ventilationOffPpm READ ventilationOffPpm CONSTANT)

public:
    using QObject::QObject;

    static int warnPpm() { return Co2Thresholds::kWarnPpm; }
    static int alarmPpm() { return Co2Thresholds::kAlarmPpm; }
    static int ventilationOffPpm() { return Co2Thresholds::kVentilationOffPpm; }
};
