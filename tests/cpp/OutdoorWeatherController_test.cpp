#include <QSignalSpy>
#include <QTest>

#include "outdoor/OutdoorWeatherController.h"

namespace
{
    const QDateTime kNow = QDateTime(QDate(2026, 12, 22), QTime(13, 30), QTimeZone::UTC);

    OutdoorWeather weatherAt(const QDateTime& time)
    {
        OutdoorWeather weather;
        weather.time = time;
        weather.temperatureC = 4.2;
        weather.humidityPct = 81.0;
        weather.weatherCode = 3;
        weather.isDay = true;
        return weather;
    }
}

class OutdoorWeatherController_test : public QObject
{
    Q_OBJECT

private slots:
    void unavailableBeforeTheFirstReading()
    {
        OutdoorWeatherController controller{RestApiConfig{}, [] { return kNow; }};
        QCOMPARE(controller.available(), false);
        QVERIFY(!controller.current().has_value());
    }

    void exposesAFreshReading()
    {
        OutdoorWeatherController controller{RestApiConfig{}, [] { return kNow; }};
        QSignalSpy spy{&controller, &OutdoorWeatherController::changed};

        controller.handleWeather(weatherAt(kNow.addSecs(-20 * 60)));

        QCOMPARE(spy.count(), 1);
        QCOMPARE(controller.available(), true);
        QCOMPARE(controller.temperatureC(), 4.2);
        QCOMPARE(controller.humidityPct(), 81.0);
        QCOMPARE(controller.weatherIcon(), QStringLiteral("\U000F0590"));
        QVERIFY(controller.current().has_value());
    }

    void readingOlderThan90MinutesIsUnavailable()
    {
        // The hub stores a new one every 15 min - this old means it stopped.
        OutdoorWeatherController controller{RestApiConfig{}, [] { return kNow; }};

        controller.handleWeather(weatherAt(kNow.addSecs(-91 * 60)));

        QCOMPARE(controller.available(), false);
        QVERIFY(!controller.current().has_value());
    }

    void readingTurnsUnavailableOnceItAges()
    {
        QDateTime now = kNow;
        OutdoorWeatherController controller{RestApiConfig{}, [&now] { return now; }};
        controller.handleWeather(weatherAt(kNow));
        QSignalSpy spy{&controller, &OutdoorWeatherController::changed};

        now = kNow.addSecs(91 * 60);
        controller.checkFreshness();

        QCOMPARE(controller.available(), false);
        QCOMPARE(spy.count(), 1);
    }

    void failedFetchKeepsTheLastReadingUntilItAges()
    {
        OutdoorWeatherController controller{RestApiConfig{}, [] { return kNow; }};
        controller.handleWeather(weatherAt(kNow));

        controller.handleFetchFailed();

        QCOMPARE(controller.available(), true);
    }
};

QTEST_MAIN(OutdoorWeatherController_test)
#include "OutdoorWeatherController_test.moc"
