#include "ClimateHistoryRestClient.h"

#include <algorithm>
#include <utility>

#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QUrlQuery>

#include "RestApiRequest.h"

ClimateHistoryRestClient::ClimateHistoryRestClient(RestApiConfig config, QObject* parent)
    : QObject(parent)
      , m_config(std::move(config))
      , m_networkManager(new QNetworkAccessManager(this))
{
}

void ClimateHistoryRestClient::fetchHistory(const QString& room, const QDateTime& start, const QDateTime& end,
                                            int limit)
{
    if (!m_config.isValid() || room.isEmpty())
        return;

    QUrlQuery query;
    query.addQueryItem(QStringLiteral("start"), start.toUTC().toString(Qt::ISODate));
    query.addQueryItem(QStringLiteral("end"), end.toUTC().toString(Qt::ISODate));
    query.addQueryItem(QStringLiteral("limit"), QString::number(limit));

    // A failed fetch keeps the chart as it is; the next poll retries.
    RestApiRequest::get(
        *m_networkManager,
        RestApiRequest::build(m_config, {QStringLiteral("rooms"), room, QStringLiteral("history")}, query), this,
        [this](const QByteArray& body) { emit historyFetched(parseHistoryResponse(body)); }, [] {});
}

namespace
{
    // `<field>` is the bucket average, `<field>_min`/`<field>_max` the true
    // extremes. Without the extremes (older REST API) they fall back to the
    // average.
    HistoryBucketValue bucketValue(const QJsonObject& object, const QString& field)
    {
        const double avg = object.value(field).toDouble();
        return {avg, object.value(field + QStringLiteral("_min")).toDouble(avg),
                object.value(field + QStringLiteral("_max")).toDouble(avg)};
    }
}

QVector<ClimateHistoryPoint> ClimateHistoryRestClient::parseHistoryResponse(const QByteArray& json)
{
    QVector<ClimateHistoryPoint> points;

    const QJsonDocument document = QJsonDocument::fromJson(json);
    if (!document.isArray())
        return points;

    for (const QJsonValue& value : document.array())
    {
        if (!value.isObject())
            continue;

        const QJsonObject object = value.toObject();
        const QDateTime time =
            QDateTime::fromString(object.value(QStringLiteral("time")).toString(), Qt::ISODateWithMs);
        if (!time.isValid())
            continue;

        ClimateHistoryPoint point;
        point.time = time;
        point.temperatureC = bucketValue(object, QStringLiteral("temperature_celsius"));
        point.co2Ppm = bucketValue(object, QStringLiteral("co2_ppm"));
        point.humidityPct = bucketValue(object, QStringLiteral("humidity_percent"));
        point.sampleCount = std::max(1, object.value(QStringLiteral("sample_count")).toInt(1));
        points.append(point);
    }
    return points;
}
