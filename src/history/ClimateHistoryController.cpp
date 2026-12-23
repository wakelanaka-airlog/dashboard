#include "ClimateHistoryController.h"

#include <utility>

#include <QDateTime>
#include <QVariantMap>

#include "ClimateHistoryStats.h"
#include "HistoryValueAxis.h"

namespace
{
    // Above the REST API's ~600 buckets per range (hub/restapi
    // HISTORY_TARGET_POINTS), which time_bucket() alignment can exceed by one.
    constexpr int kHistoryLimit = 1000;
    constexpr int kPollIntervalMs = 20000;
}

ClimateHistoryController::ClimateHistoryController(RestApiConfig restConfig, QObject* parent)
    : QObject(parent)
      , m_restClient(std::move(restConfig), this)
{
    connect(&m_restClient, &ClimateHistoryRestClient::historyFetched, this,
            [this](QVector<ClimateHistoryPoint> points)
            {
                m_points = std::move(points);
                updateDerivedData();
                emit pointsChanged();
                emit statsChanged();
            });

    m_pollTimer.setInterval(kPollIntervalMs);
    connect(&m_pollTimer, &QTimer::timeout, this, &ClimateHistoryController::refresh);
}

QString ClimateHistoryController::room() const
{
    return m_room;
}

void ClimateHistoryController::setRoom(const QString& room)
{
    if (m_room == room)
        return;
    m_room = room;
    emit roomChanged();

    if (m_room.isEmpty())
        m_pollTimer.stop();
    else
        m_pollTimer.start();

    refresh();
}

int ClimateHistoryController::selectedRangeIndex() const
{
    return m_selectedRangeIndex;
}

void ClimateHistoryController::selectRange(const int rangeIndex)
{
    if (m_selectedRangeIndex == rangeIndex)
        return;
    m_selectedRangeIndex = rangeIndex;
    emit selectedRangeIndexChanged();
    refresh();
}

int ClimateHistoryController::selectedMetricIndex() const
{
    return m_selectedMetricIndex;
}

void ClimateHistoryController::selectMetric(const int metricIndex)
{
    if (m_selectedMetricIndex == metricIndex)
        return;
    m_selectedMetricIndex = metricIndex;
    updateMetricData();
    emit selectedMetricIndexChanged();
    emit statsChanged();
}

QVariantList ClimateHistoryController::points() const
{
    return m_pointsList;
}

double ClimateHistoryController::minValue() const
{
    return m_stats.min;
}

double ClimateHistoryController::maxValue() const
{
    return m_stats.max;
}

double ClimateHistoryController::avgValue() const
{
    return m_stats.avg;
}

double ClimateHistoryController::valueAxisMin() const
{
    return m_valueAxis.min;
}

double ClimateHistoryController::valueAxisMax() const
{
    return m_valueAxis.max;
}

double ClimateHistoryController::valueAxisTickInterval() const
{
    return m_valueAxis.tickInterval;
}

double ClimateHistoryController::axisMinMs() const
{
    return static_cast<double>(m_axisMinMs);
}

double ClimateHistoryController::axisMaxMs() const
{
    return static_cast<double>(m_axisMaxMs);
}

int ClimateHistoryController::axisTickCount() const
{
    if (m_axisMaxMs <= m_axisMinMs)
        return 2;

    const qint64 interval = HistoryRangeUtil::tickIntervalMs(HistoryRangeUtil::fromIndex(m_selectedRangeIndex));
    return static_cast<int>((m_axisMaxMs - m_axisMinMs) / interval) + 1;
}

void ClimateHistoryController::refresh()
{
    if (m_room.isEmpty())
        return;

    const HistoryRange range = HistoryRangeUtil::fromIndex(m_selectedRangeIndex);
    const auto [start, end] = HistoryRangeUtil::bounds(range, QDateTime::currentDateTimeUtc());
    m_axisMinMs = start.toMSecsSinceEpoch();
    m_axisMaxMs = end.toMSecsSinceEpoch();
    emit axisChanged();
    m_restClient.fetchHistory(m_room, start, end, kHistoryLimit);
}

void ClimateHistoryController::updateDerivedData()
{
    m_pointsList.clear();
    m_pointsList.reserve(m_points.size());
    for (const ClimateHistoryPoint& point : m_points)
    {
        QVariantMap map;
        map[QStringLiteral("timestampMs")] = point.time.toMSecsSinceEpoch();
        map[QStringLiteral("temperatureC")] = point.temperatureC.avg;
        map[QStringLiteral("temperatureMinC")] = point.temperatureC.min;
        map[QStringLiteral("temperatureMaxC")] = point.temperatureC.max;
        map[QStringLiteral("co2Ppm")] = point.co2Ppm.avg;
        map[QStringLiteral("co2MinPpm")] = point.co2Ppm.min;
        map[QStringLiteral("co2MaxPpm")] = point.co2Ppm.max;
        map[QStringLiteral("humidityPct")] = point.humidityPct.avg;
        map[QStringLiteral("humidityMinPct")] = point.humidityPct.min;
        map[QStringLiteral("humidityMaxPct")] = point.humidityPct.max;
        map[QStringLiteral("sampleCount")] = point.sampleCount;
        m_pointsList.append(map);
    }
    updateMetricData();
}

void ClimateHistoryController::updateMetricData()
{
    const HistoryMetric metric = HistoryMetricUtil::fromIndex(m_selectedMetricIndex);
    m_stats = ClimateHistoryStats::forMetric(metric, m_points);
    m_valueAxis = HistoryValueAxis::forStats(metric, m_stats, !m_points.isEmpty());
}
