#pragma once

#include <chrono>

#include <QDateTime>
#include <QObject>
#include <QString>
#include <QTimer>

#include "CalibrationCommandSender.h"
#include "CalibrationResult.h"

// Tracks one CO2 calibration at a time, from the dashboard's request until the
// node's result (or a timeout), for CalibrationBanner.qml to show.
class CalibrationController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString stateName READ stateName NOTIFY stateChanged)
    Q_PROPERTY(QString room READ room NOTIFY stateChanged)
    Q_PROPERTY(int targetCo2Ppm READ targetCo2Ppm NOTIFY stateChanged)
    Q_PROPERTY(int correctionPpm READ correctionPpm NOTIFY stateChanged)
    Q_PROPERTY(int defaultTargetCo2Ppm READ defaultTargetCo2Ppm CONSTANT)
    Q_PROPERTY(int minTargetCo2Ppm READ minTargetCo2Ppm CONSTANT)
    Q_PROPERTY(int maxTargetCo2Ppm READ maxTargetCo2Ppm CONSTANT)

public:
    enum class State { Idle, Waiting, Succeeded, Failed, TimedOut, SendFailed };
    Q_ENUM(State)

    // The node takes the request only once its sensor ran >= 3 min since its
    // last restart, then needs a few seconds for the FRC itself - 10 min
    // leaves room for a node that restarted just before the request.
    static constexpr std::chrono::milliseconds kDefaultTimeout{10 * 60 * 1000};

    explicit CalibrationController(CalibrationCommandSender& sender,
                                   std::chrono::milliseconds timeout = kDefaultTimeout,
                                   QObject* parent = nullptr);

    State state() const;
    QString stateName() const;
    QString room() const;
    int targetCo2Ppm() const;
    int correctionPpm() const;
    int defaultTargetCo2Ppm() const;
    int minTargetCo2Ppm() const;
    int maxTargetCo2Ppm() const;

    Q_INVOKABLE bool requestCalibration(const QString& room, int targetCo2Ppm);
    Q_INVOKABLE void dismiss();

public slots:
    void handleResult(const QString& room, const CalibrationResult& result);

signals:
    void stateChanged();

private:
    void setState(State state);

    CalibrationCommandSender& m_sender;
    QTimer m_timeoutTimer;
    State m_state = State::Idle;
    QString m_room;
    int m_targetCo2Ppm = 0;
    int m_correctionPpm = 0;
    QDateTime m_requestedAt;
};
