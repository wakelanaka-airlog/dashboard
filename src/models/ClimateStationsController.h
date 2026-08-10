#pragma once

#include <QTimer>

#include "restapi/ClimateStationsRestClient.h"

class ClimateStationsModel;
class MqttConnectionMonitor;

class ClimateStationsController : public QObject
{
    Q_OBJECT

public:
    ClimateStationsController(RestApiConfig restConfig, MqttConnectionMonitor& mqttMonitor,
                              ClimateStationsModel& model, QObject* parent = nullptr);

    void start();

private:
    void refresh();
    void publishWithCurrentLiveness() const;

    ClimateStationsRestClient m_restClient;
    MqttConnectionMonitor& m_mqttMonitor;
    ClimateStationsModel& m_model;
    QTimer m_pollTimer;
    QVector<ClimateStation> m_latestFetchedStations;
};
