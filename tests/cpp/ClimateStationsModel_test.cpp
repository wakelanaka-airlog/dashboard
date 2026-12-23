#include <QAbstractItemModelTester>
#include <QSignalSpy>
#include <QTest>

#include "models/ClimateStationsModel.h"

class ClimateStationsModel_test : public QObject
{
    Q_OBJECT

private:
    static QVector<ClimateStation> twoStations()
    {
        ClimateStation greenhouse;
        greenhouse.name = QStringLiteral("Greenhouse");
        greenhouse.location = QStringLiteral("NODE-01");
        greenhouse.temperatureC = 22.4;
        greenhouse.co2Ppm = 612;
        greenhouse.humidityPct = 58;
        greenhouse.online = true;
        greenhouse.lastSeenText = QStringLiteral("4s ago");

        ClimateStation outdoor;
        outdoor.name = QStringLiteral("Outdoor");
        outdoor.location = QStringLiteral("NODE-03");
        outdoor.temperatureC = 17.8;
        outdoor.co2Ppm = 420;
        outdoor.humidityPct = 71;
        outdoor.online = false;
        outdoor.lastSeenText = QStringLiteral("14m ago");

        return {greenhouse, outdoor};
    }

private slots:
    void satisfiesAbstractItemModelContract()
    {
        ClimateStationsModel model;
        QAbstractItemModelTester tester(&model, QAbstractItemModelTester::FailureReportingMode::QtTest);
        model.setStations(twoStations());
    }

    void startsEmpty()
    {
        ClimateStationsModel model;
        QCOMPARE(model.rowCount(), 0);
    }

    void setStationsPopulatesRowCount()
    {
        ClimateStationsModel model;
        model.setStations(twoStations());
        QCOMPARE(model.rowCount(), 2);
    }

    void setStationsEmitsModelReset()
    {
        ClimateStationsModel model;
        QSignalSpy resetSpy(&model, &QAbstractItemModel::modelReset);
        model.setStations(twoStations());
        QCOMPARE(resetSpy.count(), 1);
    }

    void exposesCountAndOnlineCountAsProperties()
    {
        ClimateStationsModel model;
        QCOMPARE(model.count(), 0);
        QCOMPARE(model.onlineCount(), 0);

        model.setStations(twoStations());
        QCOMPARE(model.count(), 2);
        QCOMPARE(model.onlineCount(), 1);
    }

    void countAndOnlineCountEmitChangeSignalsOnSetStations()
    {
        ClimateStationsModel model;
        QSignalSpy countSpy(&model, &ClimateStationsModel::countChanged);
        QSignalSpy onlineCountSpy(&model, &ClimateStationsModel::onlineCountChanged);
        model.setStations(twoStations());
        QCOMPARE(countSpy.count(), 1);
        QCOMPARE(onlineCountSpy.count(), 1);
    }

    void exposesStationFieldsViaRoles()
    {
        ClimateStationsModel model;
        model.setStations(twoStations());
        const QModelIndex greenhouse = model.index(0, 0);

        QCOMPARE(model.data(greenhouse, ClimateStationsModel::NameRole).toString(), QStringLiteral("Greenhouse"));
        QCOMPARE(model.data(greenhouse, ClimateStationsModel::LocationRole).toString(), QStringLiteral("NODE-01"));
        QCOMPARE(model.data(greenhouse, ClimateStationsModel::TemperatureCRole).toDouble(), 22.4);
        QCOMPARE(model.data(greenhouse, ClimateStationsModel::Co2PpmRole).toInt(), 612);
        QCOMPARE(model.data(greenhouse, ClimateStationsModel::HumidityPctRole).toInt(), 58);
        QCOMPARE(model.data(greenhouse, ClimateStationsModel::OnlineRole).toBool(), true);
        QCOMPARE(model.data(greenhouse, ClimateStationsModel::LastSeenTextRole).toString(), QStringLiteral("4s ago"));

        const QModelIndex outdoor = model.index(1, 0);
        QCOMPARE(model.data(outdoor, ClimateStationsModel::OnlineRole).toBool(), false);
    }

    void exposesVentilationReminderViaRoles()
    {
        ClimateStation station;
        station.location = QStringLiteral("living_room");
        station.ventilationNeeded = true;
        station.ventilationUrgent = true;
        station.ventilationMinutes = 25;
        ClimateStationsModel model;
        model.setStations({station});
        const QModelIndex index = model.index(0, 0);

        QCOMPARE(model.data(index, ClimateStationsModel::VentilationNeededRole).toBool(), true);
        QCOMPARE(model.data(index, ClimateStationsModel::VentilationUrgentRole).toBool(), true);
        QCOMPARE(model.data(index, ClimateStationsModel::VentilationMinutesRole).toInt(), 25);
        const QHash<int, QByteArray> roles = model.roleNames();
        QCOMPARE(roles.value(ClimateStationsModel::VentilationNeededRole), QByteArray("ventilationNeeded"));
        QCOMPARE(roles.value(ClimateStationsModel::VentilationUrgentRole), QByteArray("ventilationUrgent"));
        QCOMPARE(roles.value(ClimateStationsModel::VentilationMinutesRole), QByteArray("ventilationMinutes"));
    }

    void exposesCo2TrendViaRole()
    {
        ClimateStation station;
        station.location = QStringLiteral("living_room");
        station.co2Trend = QStringLiteral("falling");
        ClimateStationsModel model;
        model.setStations({station});

        QCOMPARE(model.data(model.index(0, 0), ClimateStationsModel::Co2TrendRole).toString(),
                 QStringLiteral("falling"));
        QCOMPARE(model.roleNames().value(ClimateStationsModel::Co2TrendRole), QByteArray("co2Trend"));
    }

    void exposesHumidityAdviceViaRoles()
    {
        ClimateStation station;
        station.location = QStringLiteral("bedroom");
        station.humidityAdvice = QStringLiteral("dries");
        station.indoorAbsoluteHumidity = 11.9;
        station.outdoorAbsoluteHumidity = 5.3;
        ClimateStationsModel model;
        model.setStations({station});
        const QModelIndex index = model.index(0, 0);

        QCOMPARE(model.data(index, ClimateStationsModel::HumidityAdviceRole).toString(), QStringLiteral("dries"));
        QCOMPARE(model.data(index, ClimateStationsModel::IndoorAbsoluteHumidityRole).toDouble(), 11.9);
        QCOMPARE(model.data(index, ClimateStationsModel::OutdoorAbsoluteHumidityRole).toDouble(), 5.3);
        const QHash<int, QByteArray> roles = model.roleNames();
        QCOMPARE(roles.value(ClimateStationsModel::HumidityAdviceRole), QByteArray("humidityAdvice"));
        QCOMPARE(roles.value(ClimateStationsModel::IndoorAbsoluteHumidityRole), QByteArray("indoorAbsoluteHumidity"));
        QCOMPARE(roles.value(ClimateStationsModel::OutdoorAbsoluteHumidityRole), QByteArray("outdoorAbsoluteHumidity"));
    }

    void stationForLocationReturnsMatchingStationAsAMap()
    {
        ClimateStationsModel model;
        model.setStations(twoStations());

        const QVariantMap outdoor = model.stationForLocation(QStringLiteral("NODE-03"));
        QCOMPARE(outdoor.value(QStringLiteral("name")).toString(), QStringLiteral("Outdoor"));
        QCOMPARE(outdoor.value(QStringLiteral("temperatureC")).toDouble(), 17.8);
        QCOMPARE(outdoor.value(QStringLiteral("co2Ppm")).toInt(), 420);
        QCOMPARE(outdoor.value(QStringLiteral("humidityPct")).toInt(), 71);
        QCOMPARE(outdoor.value(QStringLiteral("online")).toBool(), false);
        QCOMPARE(outdoor.value(QStringLiteral("lastSeenText")).toString(), QStringLiteral("14m ago"));
    }

    void stationForLocationReturnsEmptyMapWhenNotFound()
    {
        ClimateStationsModel model;
        model.setStations(twoStations());

        QVERIFY(model.stationForLocation(QStringLiteral("attic")).isEmpty());
    }

    void roleNamesAreQmlFriendly()
    {
        ClimateStationsModel model;
        const QHash<int, QByteArray> roles = model.roleNames();
        QCOMPARE(roles.value(ClimateStationsModel::NameRole), QByteArray("name"));
        QCOMPARE(roles.value(ClimateStationsModel::LocationRole), QByteArray("location"));
        QCOMPARE(roles.value(ClimateStationsModel::TemperatureCRole), QByteArray("temperatureC"));
        QCOMPARE(roles.value(ClimateStationsModel::Co2PpmRole), QByteArray("co2Ppm"));
        QCOMPARE(roles.value(ClimateStationsModel::HumidityPctRole), QByteArray("humidityPct"));
        QCOMPARE(roles.value(ClimateStationsModel::OnlineRole), QByteArray("online"));
        QCOMPARE(roles.value(ClimateStationsModel::LastSeenTextRole), QByteArray("lastSeenText"));
    }
};

QTEST_MAIN(ClimateStationsModel_test)
#include "ClimateStationsModel_test.moc"
