#include "OutdoorWeatherController.h"

#include <utility>

#include "WeatherIcon.h"

namespace
{
    // The hub stores a new reading every 15 min.
    constexpr int kPollIntervalMs = 5 * 60 * 1000;
    constexpr int kFreshnessCheckIntervalMs = 60 * 1000;
}

OutdoorWeatherController::OutdoorWeatherController(RestApiConfig config, Clock clock, QObject* parent)
    : QObject(parent)
      , m_client(std::move(config), this)
      , m_clock(std::move(clock))
{
    connect(&m_client, &OutdoorRestClient::weatherFetched, this, &OutdoorWeatherController::handleWeather);
    connect(&m_client, &OutdoorRestClient::fetchFailed, this, &OutdoorWeatherController::handleFetchFailed);

    m_pollTimer.setInterval(kPollIntervalMs);
    connect(&m_pollTimer, &QTimer::timeout, &m_client, &OutdoorRestClient::fetchLatest);
    m_freshnessTimer.setInterval(kFreshnessCheckIntervalMs);
    connect(&m_freshnessTimer, &QTimer::timeout, this, &OutdoorWeatherController::checkFreshness);
}

void OutdoorWeatherController::start()
{
    m_client.fetchLatest();
    m_pollTimer.start();
    m_freshnessTimer.start();
}

bool OutdoorWeatherController::available() const
{
    return m_available;
}

double OutdoorWeatherController::temperatureC() const
{
    return m_weather ? m_weather->temperatureC : 0.0;
}

double OutdoorWeatherController::humidityPct() const
{
    return m_weather ? m_weather->humidityPct : 0.0;
}

QString OutdoorWeatherController::weatherIcon() const
{
    return m_weather ? WeatherIcon::glyphFor(m_weather->weatherCode, m_weather->isDay) : QString();
}

std::optional<OutdoorWeather> OutdoorWeatherController::current() const
{
    return m_available ? m_weather : std::nullopt;
}

void OutdoorWeatherController::handleWeather(const OutdoorWeather& weather)
{
    m_weather = weather;
    m_available = weather.isFresh(m_clock());
    emit changed();
}

void OutdoorWeatherController::handleFetchFailed()
{
    // Keep the last reading - checkFreshness() retires it once it's too old.
    checkFreshness();
}

void OutdoorWeatherController::checkFreshness()
{
    const bool available = m_weather && m_weather->isFresh(m_clock());
    if (available == m_available)
        return;
    m_available = available;
    emit changed();
}
