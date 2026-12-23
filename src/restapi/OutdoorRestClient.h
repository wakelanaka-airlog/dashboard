#pragma once

#include <optional>

#include <QObject>

#include "RestApiConfig.h"
#include "outdoor/OutdoorWeather.h"

class QNetworkAccessManager;

// GET {baseUrl}/outdoor/latest - the hub's latest outdoor reading.
class OutdoorRestClient : public QObject
{
    Q_OBJECT

public:
    explicit OutdoorRestClient(RestApiConfig config, QObject* parent = nullptr);

    void fetchLatest();

    static std::optional<OutdoorWeather> parseLatestResponse(const QByteArray& json);

signals:
    void weatherFetched(OutdoorWeather weather);
    // Not configured, unreachable, HTTP error (404 before the hub's first
    // reading) or an unusable answer.
    void fetchFailed();

private:
    RestApiConfig m_config;
    QNetworkAccessManager* m_networkManager;
};
