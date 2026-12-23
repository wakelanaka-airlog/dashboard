#pragma once

#include <functional>
#include <optional>

#include <QDateTime>
#include <QObject>
#include <QTimer>

#include "OutdoorWeather.h"
#include "restapi/OutdoorRestClient.h"

// Polls the hub's latest outdoor reading for the top bar and the humidity
// advice. A failed fetch keeps the last reading; it only counts while it is
// fresh (OutdoorWeather::kMaxAge).
class OutdoorWeatherController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool available READ available NOTIFY changed)
    Q_PROPERTY(double temperatureC READ temperatureC NOTIFY changed)
    Q_PROPERTY(double humidityPct READ humidityPct NOTIFY changed)
    Q_PROPERTY(QString weatherIcon READ weatherIcon NOTIFY changed)

public:
    using Clock = std::function<QDateTime()>;

    explicit OutdoorWeatherController(RestApiConfig config, Clock clock = &QDateTime::currentDateTimeUtc,
                                      QObject* parent = nullptr);

    void start();

    bool available() const;
    double temperatureC() const;
    double humidityPct() const;
    QString weatherIcon() const;

    // The reading if it is fresh, for the humidity advice.
    std::optional<OutdoorWeather> current() const;

public slots:
    void handleWeather(const OutdoorWeather& weather);
    void handleFetchFailed();
    // Re-evaluates freshness (timer-driven) - emits changed if it flipped.
    void checkFreshness();

signals:
    void changed();

private:
    OutdoorRestClient m_client;
    Clock m_clock;
    QTimer m_pollTimer;
    QTimer m_freshnessTimer;
    std::optional<OutdoorWeather> m_weather;
    bool m_available = false;
};
