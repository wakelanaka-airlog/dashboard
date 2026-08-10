#pragma once

#include <QDateTime>
#include <QString>
#include <QVector>

#include "ClimateStation.h"

namespace StationLiveness
{
    QString formatLastSeenText(const QDateTime& lastSeen, const QDateTime& now);

    QVector<ClimateStation> applyLiveness(QVector<ClimateStation> stations, const QHash<QString, bool>& onlineByRoom,
                                          const QHash<QString, QDateTime>& lastSeenByRoom, const QDateTime& now);
}
