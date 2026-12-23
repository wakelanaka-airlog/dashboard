#pragma once

#include <QTimer>

#include "Co2Trend.h"
#include "HumidityAdvice.h"
#include "VentilationReminder.h"
#include "restapi/ClimateStationsRestClient.h"
#include "restapi/RestApiStatus.h"

class ClimateStationsModel;
class MqttConnectionMonitor;
class OutdoorWeatherController;

class ClimateStationsController : public QObject
{
    Q_OBJECT

public:
    ClimateStationsController(RestApiConfig restConfig, MqttConnectionMonitor& mqttMonitor,
                              OutdoorWeatherController& outdoorWeather, ClimateStationsModel& model,
                              QObject* parent = nullptr);

    void start();

    RestApiStatus& restApiStatus();

private:
    void refresh();
    void publishWithCurrentLiveness();

    ClimateStationsRestClient m_restClient;
    RestApiStatus m_restApiStatus;
    MqttConnectionMonitor& m_mqttMonitor;
    OutdoorWeatherController& m_outdoorWeather;
    ClimateStationsModel& m_model;
    QTimer m_pollTimer;
    QVector<ClimateStation> m_latestFetchedStations;
    VentilationReminder m_ventilationReminder;
    Co2Trend m_co2Trend;
    HumidityAdvice m_humidityAdvice;
    QPair<qsizetype, int> m_lastLoggedSummary{-1, -1}; // stations, online - see publishWithCurrentLiveness()
};
