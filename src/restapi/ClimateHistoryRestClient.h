#pragma once

#include <QVector>

#include "RestApiConfig.h"
#include "history/ClimateHistoryPoint.h"

class QNetworkAccessManager;

class ClimateHistoryRestClient : public QObject
{
    Q_OBJECT

public:
    explicit ClimateHistoryRestClient(RestApiConfig config, QObject* parent = nullptr);

    void fetchHistory(const QString& room, const QDateTime& start, const QDateTime& end, int limit);

    static QVector<ClimateHistoryPoint> parseHistoryResponse(const QByteArray& json);

signals:
    void historyFetched(QVector<ClimateHistoryPoint> points);

private:
    RestApiConfig m_config;
    QNetworkAccessManager* m_networkManager;
};
