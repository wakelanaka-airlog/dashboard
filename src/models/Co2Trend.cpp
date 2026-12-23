#include "Co2Trend.h"

#include <QSet>

namespace
{
    // Keeping twice the window still finds a reference reading when the
    // node's readings arrive irregularly, without comparing across a long gap.
    constexpr qint64 kKeepSeconds = 2 * std::chrono::seconds(Co2Trend::kWindow).count();
}

QVector<ClimateStation> Co2Trend::apply(QVector<ClimateStation> stations)
{
    QSet<QString> present;
    for (ClimateStation& station : stations)
    {
        present.insert(station.location);
        station.co2Trend.clear();
        if (!station.readingTime.isValid())
            continue;

        QVector<Sample>& samples = m_samplesByRoom[station.location];
        // Each poll returns the latest reading again until the next one.
        if (samples.isEmpty() || samples.constLast().time < station.readingTime)
            samples.append({station.readingTime, station.co2Ppm});

        const QDateTime oldestKept = samples.constLast().time.addSecs(-kKeepSeconds);
        while (!samples.isEmpty() && samples.constFirst().time < oldestKept)
            samples.removeFirst();

        if (station.online)
            station.co2Trend = trendFor(samples);
    }

    for (auto it = m_samplesByRoom.begin(); it != m_samplesByRoom.end();)
        it = present.contains(it.key()) ? std::next(it) : m_samplesByRoom.erase(it);

    return stations;
}

QString Co2Trend::trendFor(const QVector<Sample>& samples) const
{
    const Sample& latest = samples.constLast();
    const QDateTime referenceTime = latest.time.addSecs(-std::chrono::seconds(kWindow).count());

    const Sample* reference = nullptr;
    for (const Sample& sample : samples)
    {
        if (sample.time > referenceTime)
            break;
        reference = &sample;
    }
    if (reference == nullptr)
        return {};

    const int change = latest.co2Ppm - reference->co2Ppm;
    if (change >= kMinChangePpm)
        return QStringLiteral("rising");
    if (change <= -kMinChangePpm)
        return QStringLiteral("falling");
    return QStringLiteral("steady");
}
