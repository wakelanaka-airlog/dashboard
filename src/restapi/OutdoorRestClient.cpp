#include "OutdoorRestClient.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>
#include <QNetworkAccessManager>
#include <utility>

#include "RestApiRequest.h"

OutdoorRestClient::OutdoorRestClient(RestApiConfig config, QObject* parent)
    : QObject(parent)
      , m_config(std::move(config))
      , m_networkManager(new QNetworkAccessManager(this))
{
}

void OutdoorRestClient::fetchLatest()
{
    if (!m_config.isValid())
    {
        emit fetchFailed();
        return;
    }

    RestApiRequest::get(
        *m_networkManager, RestApiRequest::build(m_config, {QStringLiteral("outdoor"), QStringLiteral("latest")}),
        this,
        [this](const QByteArray& body)
        {
            const std::optional<OutdoorWeather> weather = parseLatestResponse(body);
            if (!weather)
            {
                qWarning() << "OutdoorRestClient: unusable /outdoor/latest response";
                emit fetchFailed();
                return;
            }
            emit weatherFetched(*weather);
        },
        [this] { emit fetchFailed(); });
}

std::optional<OutdoorWeather> OutdoorRestClient::parseLatestResponse(const QByteArray& json)
{
    const QJsonDocument document = QJsonDocument::fromJson(json);
    if (!document.isObject())
        return std::nullopt;
    const QJsonObject object = document.object();

    const QJsonValue temperature = object.value(QStringLiteral("temperature_celsius"));
    const QJsonValue humidity = object.value(QStringLiteral("humidity_percent"));
    const QJsonValue weatherCode = object.value(QStringLiteral("weather_code"));
    const QJsonValue isDay = object.value(QStringLiteral("is_day"));
    if (!temperature.isDouble() || !humidity.isDouble() || !weatherCode.isDouble() || !isDay.isBool())
        return std::nullopt;

    OutdoorWeather weather;
    weather.time = QDateTime::fromString(object.value(QStringLiteral("time")).toString(), Qt::ISODateWithMs);
    if (!weather.time.isValid())
        return std::nullopt;
    weather.temperatureC = temperature.toDouble();
    weather.humidityPct = humidity.toDouble();
    weather.weatherCode = weatherCode.toInt(-1);
    weather.isDay = isDay.toBool();
    return weather;
}
