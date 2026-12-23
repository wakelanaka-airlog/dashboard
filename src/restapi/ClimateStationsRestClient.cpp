#include "ClimateStationsRestClient.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QStringList>
#include <QUrl>
#include <utility>

#include "RestApiRequest.h"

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
    {
        emit fetchFailed();
        return;
    }

    RestApiRequest::get(
        *m_networkManager, RestApiRequest::build(m_config, {QStringLiteral("rooms"), QStringLiteral("latest")}), this,
        [this](const QByteArray& body) { emit stationsFetched(parseLatestResponse(body)); },
        [this] { emit fetchFailed(); });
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
        station.readingTime =
            QDateTime::fromString(object.value(QStringLiteral("time")).toString(), Qt::ISODateWithMs);
        station.online = false;
        stations.append(station);
    }
    return stations;
}
