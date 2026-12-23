#pragma once

#include <QDateTime>
#include <QObject>

// Whether the last GET /rooms/latest succeeded, and when one last did - for
// the top bar's API pill and the "values from ..." note on the dashboard.
// Offline until the first success, like the MQTT pill.
class RestApiStatus : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool online READ online NOTIFY changed)
    // Epoch ms of the last successful fetch, 0 if none yet.
    Q_PROPERTY(qint64 lastSuccessMs READ lastSuccessMs NOTIFY changed)

public:
    using QObject::QObject;

    bool online() const;
    qint64 lastSuccessMs() const;

    void recordSuccess(const QDateTime& time);
    void recordFailure();

signals:
    void changed();

private:
    bool m_online = false;
    qint64 m_lastSuccessMs = 0;
};
