#pragma once

#include <QObject>
#include <QVector>

#include "RestApiConfig.h"
#include "models/ClimateStation.h"

class QNetworkAccessManager;

class ClimateStationsRestClient : public QObject
{
    Q_OBJECT

public:
    explicit ClimateStationsRestClient(RestApiConfig config, QObject* parent = nullptr);

    void fetchLatest();

    static QVector<ClimateStation> parseLatestResponse(const QByteArray& json);

signals:
    void stationsFetched(QVector<ClimateStation> stations);

private:
    RestApiConfig m_config;
    QNetworkAccessManager* m_networkManager;
};
