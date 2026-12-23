#include "RestApiStatus.h"

bool RestApiStatus::online() const
{
    return m_online;
}

qint64 RestApiStatus::lastSuccessMs() const
{
    return m_lastSuccessMs;
}

void RestApiStatus::recordSuccess(const QDateTime& time)
{
    m_online = true;
    m_lastSuccessMs = time.toMSecsSinceEpoch();
    emit changed();
}

void RestApiStatus::recordFailure()
{
    if (!m_online)
        return;
    m_online = false;
    emit changed();
}
