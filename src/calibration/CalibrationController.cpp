#include "CalibrationController.h"

#include "CalibrationPayload.h"

namespace
{
    // The result topic is retained, so (re)subscribing redelivers the last
    // calibration. A result older than the request belongs to an earlier
    // calibration; the margin absorbs clock drift between node and display.
    constexpr qint64 kClockSkewToleranceSeconds = 60;
}

CalibrationController::CalibrationController(CalibrationCommandSender& sender, std::chrono::milliseconds timeout,
                                             QObject* parent)
    : QObject(parent)
      , m_sender(sender)
{
    m_timeoutTimer.setSingleShot(true);
    m_timeoutTimer.setInterval(timeout);
    connect(&m_timeoutTimer, &QTimer::timeout, this, [this] {
        if (m_state == State::Waiting)
            setState(State::TimedOut);
    });
}

CalibrationController::State CalibrationController::state() const
{
    return m_state;
}

QString CalibrationController::stateName() const
{
    switch (m_state)
    {
    case State::Idle:
        return QStringLiteral("idle");
    case State::Waiting:
        return QStringLiteral("waiting");
    case State::Succeeded:
        return QStringLiteral("succeeded");
    case State::Failed:
        return QStringLiteral("failed");
    case State::TimedOut:
        return QStringLiteral("timedOut");
    case State::SendFailed:
        return QStringLiteral("sendFailed");
    }
    return QStringLiteral("idle");
}

QString CalibrationController::room() const
{
    return m_room;
}

int CalibrationController::targetCo2Ppm() const
{
    return m_targetCo2Ppm;
}

int CalibrationController::correctionPpm() const
{
    return m_correctionPpm;
}

int CalibrationController::defaultTargetCo2Ppm() const
{
    return CalibrationPayload::kDefaultTargetCo2Ppm;
}

int CalibrationController::minTargetCo2Ppm() const
{
    return CalibrationPayload::kMinTargetCo2Ppm;
}

int CalibrationController::maxTargetCo2Ppm() const
{
    return CalibrationPayload::kMaxTargetCo2Ppm;
}

bool CalibrationController::requestCalibration(const QString& room, const int targetCo2Ppm)
{
    if (!CalibrationPayload::isValidTarget(targetCo2Ppm))
        return false;

    m_room = room;
    m_targetCo2Ppm = targetCo2Ppm;
    m_correctionPpm = 0;
    m_requestedAt = QDateTime::currentDateTimeUtc();

    if (!m_sender.sendCalibrationCommand(room, targetCo2Ppm))
    {
        m_timeoutTimer.stop();
        setState(State::SendFailed);
        return false;
    }

    m_timeoutTimer.start();
    setState(State::Waiting);
    emit stateChanged(); // room/target may have changed even if state didn't
    return true;
}

void CalibrationController::dismiss()
{
    m_timeoutTimer.stop();
    setState(State::Idle);
}

QVariantMap CalibrationController::lastCalibration(const QString& room) const
{
    const auto it = m_lastByRoom.constFind(room);
    if (it == m_lastByRoom.constEnd())
        return {};
    return {
        {QStringLiteral("timestampMs"), it->time.toMSecsSinceEpoch()},
        {QStringLiteral("success"), it->success},
        {QStringLiteral("targetCo2Ppm"), it->targetCo2Ppm},
        {QStringLiteral("correctionPpm"), it->correctionPpm},
    };
}

void CalibrationController::handleResult(const QString& room, const CalibrationResult& result)
{
    rememberLastCalibration(room, result);

    if (m_state != State::Waiting && m_state != State::TimedOut)
        return;
    if (room != m_room)
        return;
    if (result.time < m_requestedAt.addSecs(-kClockSkewToleranceSeconds))
        return;

    m_timeoutTimer.stop();
    m_correctionPpm = result.correctionPpm;
    setState(result.success ? State::Succeeded : State::Failed);
}

void CalibrationController::rememberLastCalibration(const QString& room, const CalibrationResult& result)
{
    // A retained result is redelivered on every reconnect; it must not
    // replace a newer one seen meanwhile.
    const auto it = m_lastByRoom.constFind(room);
    if (it != m_lastByRoom.constEnd() && it->time >= result.time)
        return;
    m_lastByRoom.insert(room, result);
    emit lastCalibrationsChanged();
}

void CalibrationController::setState(const State state)
{
    if (m_state == state)
        return;
    m_state = state;
    emit stateChanged();
}
