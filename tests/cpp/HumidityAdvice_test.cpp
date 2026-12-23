#include <QTest>

#include "models/HumidityAdvice.h"

namespace
{
    const QDateTime kNow = QDateTime(QDate(2026, 12, 22), QTime(13, 0), QTimeZone::UTC);

    ClimateStation room(double temperatureC, int humidityPct, bool online = true,
                        const QString& location = QStringLiteral("bedroom"))
    {
        ClimateStation station;
        station.location = location;
        station.temperatureC = temperatureC;
        station.humidityPct = humidityPct;
        station.online = online;
        return station;
    }

    OutdoorWeather outdoor(double temperatureC, double humidityPct)
    {
        OutdoorWeather weather;
        weather.time = kNow;
        weather.temperatureC = temperatureC;
        weather.humidityPct = humidityPct;
        return weather;
    }

    ClimateStation applyOne(HumidityAdvice& advice, const ClimateStation& station,
                            const std::optional<OutdoorWeather>& weather)
    {
        return advice.apply({station}, weather).first();
    }
}

class HumidityAdvice_test : public QObject
{
    Q_OBJECT

private slots:
    void absoluteHumidityMatchesReferenceValues()
    {
        // Saturation at 20 C is ~17.3 g/m3; at 0 C ~4.85 g/m3.
        QVERIFY(qAbs(HumidityAdvice::absoluteHumidityGm3(20.0, 50.0) - 8.64) < 0.05);
        QVERIFY(qAbs(HumidityAdvice::absoluteHumidityGm3(0.0, 80.0) - 3.88) < 0.05);
        QVERIFY(qAbs(HumidityAdvice::absoluteHumidityGm3(-10.0, 100.0) - 2.36) < 0.05);
    }

    void humidRoomAndDrierOutdoorAirAdvisesVentilating()
    {
        // Winter: 90 % outside at 3 C holds far less water than 65 % at 21 C.
        HumidityAdvice advice;
        const ClimateStation result = applyOne(advice, room(21.0, 65), outdoor(3.0, 90.0));

        QCOMPARE(result.humidityAdvice, QStringLiteral("dries"));
        QVERIFY(qAbs(result.indoorAbsoluteHumidity - 11.9) < 0.1);
        QVERIFY(qAbs(result.outdoorAbsoluteHumidity - 5.3) < 0.1);
    }

    void humidRoomAndHumidOutdoorAirSaysVentilatingWontHelp()
    {
        // Muggy summer day: the outdoor air carries more water than the room.
        HumidityAdvice advice;
        QCOMPARE(applyOne(advice, room(24.0, 65), outdoor(28.0, 70.0)).humidityAdvice,
                 QStringLiteral("humidOutside"));
    }

    void outdoorAirOnlySlightlyDrierDoesNotCount()
    {
        // Less than 1 g/m3 drier changes nothing noticeable.
        HumidityAdvice advice;
        const double indoor = HumidityAdvice::absoluteHumidityGm3(21.0, 62.0);
        ClimateStation station = room(21.0, 62);
        // Outdoor at the same temperature, 0.5 g/m3 drier.
        const double outdoorPct = (indoor - 0.5) / indoor * 62.0;
        QCOMPARE(applyOne(advice, station, outdoor(21.0, outdoorPct)).humidityAdvice,
                 QStringLiteral("humidOutside"));
    }

    void noAdviceAtOrBelow60Percent()
    {
        HumidityAdvice advice;
        QCOMPARE(applyOne(advice, room(21.0, 60), outdoor(3.0, 90.0)).humidityAdvice, QString());
    }

    void hysteresisKeepsAdviceUntilBelow58Percent()
    {
        HumidityAdvice advice;
        QCOMPARE(applyOne(advice, room(21.0, 61), outdoor(3.0, 90.0)).humidityAdvice, QStringLiteral("dries"));
        QCOMPARE(applyOne(advice, room(21.0, 59), outdoor(3.0, 90.0)).humidityAdvice, QStringLiteral("dries"));
        QCOMPARE(applyOne(advice, room(21.0, 58), outdoor(3.0, 90.0)).humidityAdvice, QStringLiteral("dries"));
        QCOMPARE(applyOne(advice, room(21.0, 57), outdoor(3.0, 90.0)).humidityAdvice, QString());
        QCOMPARE(applyOne(advice, room(21.0, 59), outdoor(3.0, 90.0)).humidityAdvice, QString());
    }

    void noAdviceWithoutOutdoorData()
    {
        HumidityAdvice advice;
        QCOMPARE(applyOne(advice, room(21.0, 70), std::nullopt).humidityAdvice, QString());
    }

    void noAdviceForOfflineStation()
    {
        HumidityAdvice advice;
        QCOMPARE(applyOne(advice, room(21.0, 70, false), outdoor(3.0, 90.0)).humidityAdvice, QString());
    }

    void tracksRoomsIndependentlyAndForgetsMissingOnes()
    {
        HumidityAdvice advice;
        advice.apply({room(21.0, 61), room(21.0, 50, true, QStringLiteral("office"))}, outdoor(3.0, 90.0));
        // bedroom disappears from one update: its state is forgotten.
        advice.apply({room(21.0, 50, true, QStringLiteral("office"))}, outdoor(3.0, 90.0));

        QCOMPARE(applyOne(advice, room(21.0, 59), outdoor(3.0, 90.0)).humidityAdvice, QString());
    }
};

QTEST_MAIN(HumidityAdvice_test)
#include "HumidityAdvice_test.moc"
