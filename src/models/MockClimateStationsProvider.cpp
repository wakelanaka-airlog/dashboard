#include "MockClimateStationsProvider.h"

QVector<ClimateStation> MockClimateStationsProvider::fetchAll() const
{
    return {
        {QStringLiteral("Greenhouse"), QStringLiteral("NODE-01"), 22.4, 612, 58, true, QStringLiteral("4s ago")},
        {QStringLiteral("Nursery"), QStringLiteral("NODE-02"), 24.1, 1180, 62, true, QStringLiteral("2s ago")},
        {QStringLiteral("Outdoor"), QStringLiteral("NODE-03"), 17.8, 420, 71, false, QStringLiteral("14m ago")},
        {QStringLiteral("Basement"), QStringLiteral("NODE-04"), 15.9, 480, 66, true, QStringLiteral("8s ago")},
    };
}
