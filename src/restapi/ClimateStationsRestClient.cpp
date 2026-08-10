#include "ClimateStationsRestClient.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QStringList>
#include <QUrl>
#include <utility>

namespace
{
    QString humanizeRoomName(const QString& room)
    {
        const QStringList words = room.split(QLatin1Char('_'), Qt::SkipEmptyParts);
        QStringList capitalized;
        capitalized.reserve(words.size());
        for (const QString& word : words)
            capitalized << word.left(1).toUpper() + word.mid(1).toLower();
        return capitalized.join(QLatin1Char(' '));
    }
}

ClimateStationsRestClient::ClimateStationsRestClient(RestApiConfig config, QObject* parent)
    : QObject(parent)
      , m_config(std::move(config))
      , m_networkManager(new QNetworkAccessManager(this))
{
}

void ClimateStationsRestClient::fetchLatest()
{
    if (!m_config.isValid())
        return;

    QNetworkRequest request{QUrl(m_config.baseUrl + QStringLiteral("/rooms/latest"))};
    if (!m_config.apiKey.isEmpty())
        request.setRawHeader("X-API-Key", m_config.apiKey.toUtf8());

    QNetworkReply* reply = m_networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]
    {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError)
        {
            qWarning() << "ClimateStationsRestClient: GET /rooms/latest failed:" << reply->errorString();
            return;
        }
        emit stationsFetched(parseLatestResponse(reply->readAll()));
    });
}

QVector<ClimateStation> ClimateStationsRestClient::parseLatestResponse(const QByteArray& json)
{
    QVector<ClimateStation> stations;

    const QJsonDocument document = QJsonDocument::fromJson(json);
    if (!document.isArray())
        return stations;

    for (const QJsonValue& value : document.array())
    {
        if (!value.isObject())
            continue;

        const QJsonObject object = value.toObject();
        const QString room = object.value(QStringLiteral("room")).toString();
        if (room.isEmpty())
            continue;

        ClimateStation station;
        station.name = humanizeRoomName(room);
        station.location = room;
        station.temperatureC = object.value(QStringLiteral("temperature_celsius")).toDouble();
        station.co2Ppm = object.value(QStringLiteral("co2_ppm")).toInt();
        station.humidityPct = qRound(object.value(QStringLiteral("humidity_percent")).toDouble());
        station.online = false;
        stations.append(station);
    }
    return stations;
}
