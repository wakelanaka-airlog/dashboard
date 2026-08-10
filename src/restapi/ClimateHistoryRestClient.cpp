#include "ClimateHistoryRestClient.h"

#include <utility>

#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>
#include <QUrlQuery>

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

    QUrl url(m_config.baseUrl + QStringLiteral("/rooms/") + room + QStringLiteral("/history"));
    QUrlQuery query;
    query.addQueryItem(QStringLiteral("start"), start.toUTC().toString(Qt::ISODate));
    query.addQueryItem(QStringLiteral("end"), end.toUTC().toString(Qt::ISODate));
    query.addQueryItem(QStringLiteral("limit"), QString::number(limit));
    url.setQuery(query);

    QNetworkRequest request{url};
    if (!m_config.apiKey.isEmpty())
        request.setRawHeader("X-API-Key", m_config.apiKey.toUtf8());

    QNetworkReply* reply = m_networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]
    {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError)
        {
            qWarning() << "ClimateHistoryRestClient: GET" << reply->url() << "failed:" << reply->errorString();
            return;
        }
        emit historyFetched(parseHistoryResponse(reply->readAll()));
    });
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
        point.temperatureC = object.value(QStringLiteral("temperature_celsius")).toDouble();
        point.co2Ppm = object.value(QStringLiteral("co2_ppm")).toInt();
        point.humidityPct = object.value(QStringLiteral("humidity_percent")).toDouble();
        points.append(point);
    }
    return points;
}
