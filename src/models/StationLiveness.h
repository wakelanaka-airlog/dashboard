#pragma once

#include <QDateTime>
#include <QString>
#include <QVector>

#include "ClimateStation.h"

namespace StationLiveness
{
    QString formatLastSeenText(const QDateTime& lastSeen, const QDateTime& now);

    // Fills online/lastSeenText per station. While the dashboard isn't
    // connected to the broker (brokerConnected false), every station is
    // offline: the per-room status can't be trusted, a node switched off
    // meanwhile would still look online.
    QVector<ClimateStation> applyLiveness(QVector<ClimateStation> stations, const QHash<QString, bool>& onlineByRoom,
                                          const QHash<QString, QDateTime>& lastSeenByRoom, bool brokerConnected,
                                          const QDateTime& now);
}
