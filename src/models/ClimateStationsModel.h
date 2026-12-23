#pragma once

#include <QAbstractListModel>
#include <QVariantMap>
#include <QVector>

#include "ClimateStation.h"

class ClimateStationsModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(int onlineCount READ onlineCount NOTIFY onlineCountChanged)

public:
    enum Role
    {
        NameRole = Qt::UserRole + 1,
        LocationRole,
        TemperatureCRole,
        Co2PpmRole,
        HumidityPctRole,
        OnlineRole,
        LastSeenTextRole,
        VentilationNeededRole,
        VentilationUrgentRole,
        VentilationMinutesRole,
        Co2TrendRole,
        HumidityAdviceRole,
        IndoorAbsoluteHumidityRole,
        OutdoorAbsoluteHumidityRole,
    };

    Q_ENUM(Role)

    explicit ClimateStationsModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setStations(QVector<ClimateStation> stations);

    int count() const;
    int onlineCount() const;

    Q_INVOKABLE QVariantMap stationForLocation(const QString& location) const;

signals:
    void countChanged();
    void onlineCountChanged();

private:
    QVector<ClimateStation> m_stations;
};
