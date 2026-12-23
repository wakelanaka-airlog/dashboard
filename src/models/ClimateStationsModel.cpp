#include "ClimateStationsModel.h"

#include <algorithm>

ClimateStationsModel::ClimateStationsModel(QObject* parent)
    : QAbstractListModel(parent)
{
}

int ClimateStationsModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid())
        return 0;
    return m_stations.size();
}

QVariant ClimateStationsModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_stations.size())
        return {};

    const ClimateStation& station = m_stations.at(index.row());
    switch (role)
    {
    case NameRole:
        return station.name;
    case LocationRole:
        return station.location;
    case TemperatureCRole:
        return station.temperatureC;
    case Co2PpmRole:
        return station.co2Ppm;
    case HumidityPctRole:
        return station.humidityPct;
    case OnlineRole:
        return station.online;
    case LastSeenTextRole:
        return station.lastSeenText;
    case VentilationNeededRole:
        return station.ventilationNeeded;
    case VentilationUrgentRole:
        return station.ventilationUrgent;
    case VentilationMinutesRole:
        return station.ventilationMinutes;
    case Co2TrendRole:
        return station.co2Trend;
    case HumidityAdviceRole:
        return station.humidityAdvice;
    case IndoorAbsoluteHumidityRole:
        return station.indoorAbsoluteHumidity;
    case OutdoorAbsoluteHumidityRole:
        return station.outdoorAbsoluteHumidity;
    default:
        return {};
    }
}

QHash<int, QByteArray> ClimateStationsModel::roleNames() const
{
    return {
        {NameRole, "name"},
        {LocationRole, "location"},
        {TemperatureCRole, "temperatureC"},
        {Co2PpmRole, "co2Ppm"},
        {HumidityPctRole, "humidityPct"},
        {OnlineRole, "online"},
        {LastSeenTextRole, "lastSeenText"},
        {VentilationNeededRole, "ventilationNeeded"},
        {VentilationUrgentRole, "ventilationUrgent"},
        {VentilationMinutesRole, "ventilationMinutes"},
        {Co2TrendRole, "co2Trend"},
        {HumidityAdviceRole, "humidityAdvice"},
        {IndoorAbsoluteHumidityRole, "indoorAbsoluteHumidity"},
        {OutdoorAbsoluteHumidityRole, "outdoorAbsoluteHumidity"},
    };
}

void ClimateStationsModel::setStations(QVector<ClimateStation> stations)
{
    beginResetModel();
    m_stations = std::move(stations);
    endResetModel();
    emit countChanged();
    emit onlineCountChanged();
}

int ClimateStationsModel::count() const
{
    return m_stations.size();
}

int ClimateStationsModel::onlineCount() const
{
    return std::count_if(m_stations.cbegin(), m_stations.cend(),
                         [](const ClimateStation& s) { return s.online; });
}

QVariantMap ClimateStationsModel::stationForLocation(const QString& location) const
{
    const auto it = std::find_if(m_stations.cbegin(), m_stations.cend(),
                                 [&location](const ClimateStation& s) { return s.location == location; });
    if (it == m_stations.cend())
        return {};

    const QModelIndex stationIndex = index(static_cast<int>(std::distance(m_stations.cbegin(), it)), 0);
    const QHash<int, QByteArray> roles = roleNames();

    QVariantMap result;
    for (auto roleIt = roles.constBegin(); roleIt != roles.constEnd(); ++roleIt)
        result.insert(QString::fromUtf8(roleIt.value()), data(stationIndex, roleIt.key()));
    return result;
}
