#include "ClimateStationsController.h"

#include <utility>

#include "ClimateStationsModel.h"
#include "StationLiveness.h"
#include "mqtt/MqttConnectionMonitor.h"

namespace
{
    constexpr int kPollIntervalMs = 20000;
}

ClimateStationsController::ClimateStationsController(RestApiConfig restConfig, MqttConnectionMonitor& mqttMonitor,
                                                     ClimateStationsModel& model, QObject* parent)
    : QObject(parent)
      , m_restClient(std::move(restConfig), this)
      , m_mqttMonitor(mqttMonitor)
      , m_model(model)
{
    connect(&m_restClient, &ClimateStationsRestClient::stationsFetched, this,
            [this](QVector<ClimateStation> stations)
            {
                m_latestFetchedStations = std::move(stations);
                publishWithCurrentLiveness();
            });

    connect(&m_mqttMonitor, &MqttConnectionMonitor::roomSeen, this,
            [this](const QString&) { publishWithCurrentLiveness(); });

    m_pollTimer.setInterval(kPollIntervalMs);
    connect(&m_pollTimer, &QTimer::timeout, this, &ClimateStationsController::refresh);
}

void ClimateStationsController::start()
{
    refresh();
    m_pollTimer.start();
}

void ClimateStationsController::refresh()
{
    m_restClient.fetchLatest();
}

void ClimateStationsController::publishWithCurrentLiveness() const
{
    const QVector<ClimateStation> stations = StationLiveness::applyLiveness(
        m_latestFetchedStations, m_mqttMonitor.onlineByRoom(), m_mqttMonitor.lastSeenByRoom(),
        QDateTime::currentDateTimeUtc());

    int onlineCount = 0;
    for (const ClimateStation& station : stations)
        onlineCount += station.online ? 1 : 0;
    qInfo() << "ClimateStationsController: publishing" << stations.size() << "station(s)," << onlineCount
        << "online";

    m_model.setStations(stations);
}
