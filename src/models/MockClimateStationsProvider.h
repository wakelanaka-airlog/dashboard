#pragma once

#include <QVector>

#include "ClimateStation.h"

class MockClimateStationsProvider
{
public:
    QVector<ClimateStation> fetchAll() const;
};
