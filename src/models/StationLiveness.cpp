#include "StationLiveness.h"

QString StationLiveness::formatLastSeenText(const QDateTime& lastSeen, const QDateTime& now)
{
    if (!lastSeen.isValid())
        return QStringLiteral("never");

    const qint64 seconds = qMax<qint64>(0, lastSeen.secsTo(now));
    if (seconds < 60)
        return QStringLiteral("%1s ago").arg(seconds);
    if (seconds < 3600)
        return QStringLiteral("%1m ago").arg(seconds / 60);
    return QStringLiteral("%1h ago").arg(seconds / 3600);
}

QVector<ClimateStation> StationLiveness::applyLiveness(QVector<ClimateStation> stations,
                                                       const QHash<QString, bool>& onlineByRoom,
                                                       const QHash<QString, QDateTime>& lastSeenByRoom,
                                                       const bool brokerConnected, const QDateTime& now)
{
    for (ClimateStation& station : stations)
    {
        station.online = brokerConnected && onlineByRoom.value(station.location, false);
        station.lastSeenText = formatLastSeenText(lastSeenByRoom.value(station.location), now);
    }
    return stations;
}
