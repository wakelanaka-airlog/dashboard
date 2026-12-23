#include <QTest>

#include "models/VentilationReminder.h"

namespace
{
    const QDateTime kStart = QDateTime(QDate(2026, 12, 22), QTime(12, 0), QTimeZone::UTC);

    ClimateStation station(const QString& location, int co2Ppm, bool online = true)
    {
        ClimateStation result;
        result.location = location;
        result.co2Ppm = co2Ppm;
        result.online = online;
        return result;
    }

    ClimateStation applyOne(VentilationReminder& reminder, int co2Ppm, const QDateTime& now, bool online = true)
    {
        return reminder.apply({station(QStringLiteral("living_room"), co2Ppm, online)}, now).first();
    }
}

class VentilationReminder_test : public QObject
{
    Q_OBJECT

private slots:
    void staysOffBelow1400()
    {
        VentilationReminder reminder;
        QVERIFY(!applyOne(reminder, 1399, kStart).ventilationNeeded);
    }

    void turnsOnAt1400()
    {
        VentilationReminder reminder;
        const ClimateStation result = applyOne(reminder, 1400, kStart);
        QVERIFY(result.ventilationNeeded);
        QVERIFY(!result.ventilationUrgent);
        QCOMPARE(result.ventilationMinutes, 0);
    }

    void staysOnBetween1350And1400()
    {
        // Hysteresis: readings jitter by +-10-20 ppm, the reminder mustn't flicker.
        VentilationReminder reminder;
        applyOne(reminder, 1420, kStart);
        QVERIFY(applyOne(reminder, 1390, kStart.addSecs(30)).ventilationNeeded);
        QVERIFY(applyOne(reminder, 1350, kStart.addSecs(60)).ventilationNeeded);
    }

    void turnsOffBelow1350()
    {
        VentilationReminder reminder;
        applyOne(reminder, 1420, kStart);
        QVERIFY(!applyOne(reminder, 1349, kStart.addSecs(30)).ventilationNeeded);
        // and needs 1400 again to come back
        QVERIFY(!applyOne(reminder, 1390, kStart.addSecs(60)).ventilationNeeded);
        QVERIFY(applyOne(reminder, 1400, kStart.addSecs(90)).ventilationNeeded);
    }

    void countsMinutesSinceItTurnedOn()
    {
        VentilationReminder reminder;
        applyOne(reminder, 1450, kStart);
        QCOMPARE(applyOne(reminder, 1500, kStart.addSecs(25 * 60 + 40)).ventilationMinutes, 25);
    }

    void durationRestartsAfterTurningOff()
    {
        VentilationReminder reminder;
        applyOne(reminder, 1450, kStart);
        applyOne(reminder, 1200, kStart.addSecs(10 * 60));
        QCOMPARE(applyOne(reminder, 1450, kStart.addSecs(20 * 60)).ventilationMinutes, 0);
    }

    void urgentFrom2000()
    {
        VentilationReminder reminder;
        QVERIFY(!applyOne(reminder, 1999, kStart).ventilationUrgent);
        const ClimateStation result = applyOne(reminder, 2000, kStart.addSecs(30));
        QVERIFY(result.ventilationUrgent);
        // duration keeps counting from the first time above 1400
        QCOMPARE(result.ventilationMinutes, 0);
        QCOMPARE(applyOne(reminder, 2100, kStart.addSecs(5 * 60)).ventilationMinutes, 5);
    }

    void hiddenWhileOfflineButKeepsItsStart()
    {
        // An offline node's last value is stale - don't remind on it. A short
        // outage while the room is still stuffy doesn't reset the duration.
        VentilationReminder reminder;
        applyOne(reminder, 1500, kStart);
        QVERIFY(!applyOne(reminder, 1500, kStart.addSecs(60), false).ventilationNeeded);
        QCOMPARE(applyOne(reminder, 1500, kStart.addSecs(10 * 60)).ventilationMinutes, 10);
    }

    void roomsAreTrackedIndependently()
    {
        VentilationReminder reminder;
        const QVector<ClimateStation> result = reminder.apply(
            {station(QStringLiteral("living_room"), 1500), station(QStringLiteral("bedroom"), 900)}, kStart);
        QVERIFY(result.at(0).ventilationNeeded);
        QVERIFY(!result.at(1).ventilationNeeded);
    }

    void roomThatDisappearsStartsFreshWhenItReturns()
    {
        VentilationReminder reminder;
        applyOne(reminder, 1500, kStart);
        reminder.apply({}, kStart.addSecs(60));
        QCOMPARE(applyOne(reminder, 1500, kStart.addSecs(10 * 60)).ventilationMinutes, 0);
    }
};

QTEST_MAIN(VentilationReminder_test)
#include "VentilationReminder_test.moc"
