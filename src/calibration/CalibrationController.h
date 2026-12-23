#pragma once

#include <chrono>

#include <QDateTime>
#include <QHash>
#include <QObject>
#include <QString>
#include <QTimer>
#include <QVariantMap>

#include "CalibrationCommandSender.h"
#include "CalibrationResult.h"

// Tracks one CO2 calibration at a time, from the dashboard's request until the
// node's result (or a timeout), for CalibrationBanner.qml to show. Also keeps
// every room's last calibration result, for CalibrationDialog.qml.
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

    // The room's newest calibration result seen since startup - the broker
    // redelivers each node's retained result on connect - as
    // {timestampMs, success, targetCo2Ppm, correctionPpm}; {} if none.
    Q_INVOKABLE QVariantMap lastCalibration(const QString& room) const;

public slots:
    void handleResult(const QString& room, const CalibrationResult& result);

signals:
    void stateChanged();
    void lastCalibrationsChanged();

private:
    void setState(State state);
    void rememberLastCalibration(const QString& room, const CalibrationResult& result);

    CalibrationCommandSender& m_sender;
    QTimer m_timeoutTimer;
    State m_state = State::Idle;
    QString m_room;
    int m_targetCo2Ppm = 0;
    int m_correctionPpm = 0;
    QDateTime m_requestedAt;
    QHash<QString, CalibrationResult> m_lastByRoom;
};
