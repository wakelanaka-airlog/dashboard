#include "ClimateStationsController.h"

#include <utility>

#include "ClimateStationsModel.h"
#include "StationLiveness.h"
#include "mqtt/MqttConnectionMonitor.h"
#include "outdoor/OutdoorWeatherController.h"

namespace
{
    constexpr int kPollIntervalMs = 20000;
}

ClimateStationsController::ClimateStationsController(RestApiConfig restConfig, MqttConnectionMonitor& mqttMonitor,
                                                     OutdoorWeatherController& outdoorWeather,
                                                     ClimateStationsModel& model, QObject* parent)
    : QObject(parent)
      , m_restClient(std::move(restConfig), this)
      , m_mqttMonitor(mqttMonitor)
      , m_outdoorWeather(outdoorWeather)
      , m_model(model)
{
    connect(&m_restClient, &ClimateStationsRestClient::stationsFetched, this,
            [this](QVector<ClimateStation> stations)
            {
                m_restApiStatus.recordSuccess(QDateTime::currentDateTimeUtc());
                m_latestFetchedStations = std::move(stations);
                publishWithCurrentLiveness();
            });
    // The tiles keep the last fetched values; the status makes their age visible.
    connect(&m_restClient, &ClimateStationsRestClient::fetchFailed, &m_restApiStatus,
            &RestApiStatus::recordFailure);

    connect(&m_mqttMonitor, &MqttConnectionMonitor::roomSeen, this,
            [this](const QString&) { publishWithCurrentLiveness(); });
    // Losing (or regaining) the broker changes every station's liveness.
    connect(&m_mqttMonitor, &MqttConnectionMonitor::onlineChanged, this,
            &ClimateStationsController::publishWithCurrentLiveness);
    // New, or no longer fresh, outdoor data changes the humidity advice.
    connect(&m_outdoorWeather, &OutdoorWeatherController::changed, this,
            &ClimateStationsController::publishWithCurrentLiveness);

    m_pollTimer.setInterval(kPollIntervalMs);
    connect(&m_pollTimer, &QTimer::timeout, this, &ClimateStationsController::refresh);
}

void ClimateStationsController::start()
{
    refresh();
    m_pollTimer.start();
}

RestApiStatus& ClimateStationsController::restApiStatus()
{
    return m_restApiStatus;
}

void ClimateStationsController::refresh()
{
    m_restClient.fetchLatest();
}

void ClimateStationsController::publishWithCurrentLiveness()
{
    const QDateTime now = QDateTime::currentDateTimeUtc();
    // Liveness first: reminder, trend and advice are hidden for offline stations.
    const QVector<ClimateStation> stations = m_humidityAdvice.apply(
        m_co2Trend.apply(m_ventilationReminder.apply(
            StationLiveness::applyLiveness(m_latestFetchedStations, m_mqttMonitor.onlineByRoom(),
                                           m_mqttMonitor.lastSeenByRoom(), m_mqttMonitor.online(), now),
            now)),
        m_outdoorWeather.current());

    int onlineCount = 0;
    for (const ClimateStation& station : stations)
        onlineCount += station.online ? 1 : 0;
    // Publishing happens on every measurement message, poll and connection
    // change - log only when the summary changes, not ~10k lines a day.
    const QPair<qsizetype, int> summary{stations.size(), onlineCount};
    if (summary != m_lastLoggedSummary)
    {
        qInfo() << "ClimateStationsController:" << stations.size() << "station(s)," << onlineCount << "online";
        m_lastLoggedSummary = summary;
    }

    m_model.setStations(stations);
}
