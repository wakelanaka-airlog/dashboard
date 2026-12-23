#include <QTest>

#include "outdoor/WeatherIcon.h"

class WeatherIcon_test : public QObject
{
    Q_OBJECT

private slots:
    void mapsWmoCodesToNerdFontWeatherGlyphs_data()
    {
        QTest::addColumn<int>("code");
        QTest::addColumn<bool>("isDay");
        QTest::addColumn<QString>("glyph");

        QTest::newRow("clear day") << 0 << true << QStringLiteral("\U000F0599");          // md-weather_sunny
        QTest::newRow("clear night") << 0 << false << QStringLiteral("\U000F0594");       // md-weather_night
        QTest::newRow("partly cloudy day") << 2 << true << QStringLiteral("\U000F0595");  // md-weather_partly_cloudy
        QTest::newRow("partly cloudy night") << 1 << false << QStringLiteral("\U000F0F31");
        QTest::newRow("overcast") << 3 << true << QStringLiteral("\U000F0590");           // md-weather_cloudy
        QTest::newRow("fog") << 48 << true << QStringLiteral("\U000F0591");
        QTest::newRow("drizzle") << 53 << true << QStringLiteral("\U000F0597");           // md-weather_rainy
        QTest::newRow("rain") << 63 << true << QStringLiteral("\U000F0597");
        QTest::newRow("heavy rain") << 65 << true << QStringLiteral("\U000F0596");        // md-weather_pouring
        QTest::newRow("freezing rain") << 67 << true << QStringLiteral("\U000F067F");     // md-weather_snowy_rainy
        QTest::newRow("snow") << 73 << true << QStringLiteral("\U000F0598");
        QTest::newRow("heavy snow") << 75 << true << QStringLiteral("\U000F0F36");
        QTest::newRow("rain showers") << 80 << true << QStringLiteral("\U000F0F33");      // md-weather_partly_rainy
        QTest::newRow("violent showers") << 82 << true << QStringLiteral("\U000F0596");
        QTest::newRow("snow showers") << 85 << true << QStringLiteral("\U000F0F34");
        QTest::newRow("thunderstorm") << 95 << true << QStringLiteral("\U000F067E");      // md-weather_lightning_rainy
        QTest::newRow("thunderstorm with hail") << 99 << true << QStringLiteral("\U000F0592");
    }

    void mapsWmoCodesToNerdFontWeatherGlyphs()
    {
        QFETCH(int, code);
        QFETCH(bool, isDay);
        QFETCH(QString, glyph);
        QCOMPARE(WeatherIcon::glyphFor(code, isDay), glyph);
    }

    void unknownCodeHasNoGlyph()
    {
        QCOMPARE(WeatherIcon::glyphFor(42, true), QString());
        QCOMPARE(WeatherIcon::glyphFor(-1, true), QString());
    }
};

QTEST_MAIN(WeatherIcon_test)
#include "WeatherIcon_test.moc"
