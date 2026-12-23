#include "VentilationReminder.h"

#include <QSet>

QVector<ClimateStation> VentilationReminder::apply(QVector<ClimateStation> stations, const QDateTime& now)
{
    QSet<QString> present;
    for (ClimateStation& station : stations)
    {
        present.insert(station.location);
        if (station.online)
        {
            const bool wasOn = m_onSince.contains(station.location);
            if (!wasOn && station.co2Ppm >= kOnPpm)
                m_onSince.insert(station.location, now);
            else if (wasOn && station.co2Ppm < kOffPpm)
                m_onSince.remove(station.location);
        }

        const auto onSince = m_onSince.constFind(station.location);
        station.ventilationNeeded = station.online && onSince != m_onSince.cend();
        station.ventilationUrgent = station.ventilationNeeded && station.co2Ppm >= kUrgentPpm;
        station.ventilationMinutes =
            station.ventilationNeeded ? static_cast<int>(onSince.value().secsTo(now) / 60) : 0;
    }

    for (auto it = m_onSince.begin(); it != m_onSince.end();)
        it = present.contains(it.key()) ? std::next(it) : m_onSince.erase(it);

    return stations;
}
