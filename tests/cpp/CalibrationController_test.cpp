#include <QSignalSpy>
#include <QTest>

#include "calibration/CalibrationController.h"

namespace
{
    class FakeSender : public CalibrationCommandSender
    {
    public:
        bool sendCalibrationCommand(const QString& room, int targetCo2Ppm) override
        {
            ++sendCount;
            lastRoom = room;
            lastTarget = targetCo2Ppm;
            return sendResult;
        }

        int sendCount = 0;
        QString lastRoom;
        int lastTarget = 0;
        bool sendResult = true;
    };

    CalibrationResult freshResult(bool success, int correctionPpm = 0)
    {
        return CalibrationResult{QDateTime::currentDateTimeUtc(), 425, success, correctionPpm};
    }
}

class CalibrationController_test : public QObject
{
    Q_OBJECT

private slots:
    void startsIdle()
    {
        FakeSender sender;
        CalibrationController controller{sender};

        QCOMPARE(controller.state(), CalibrationController::State::Idle);
        QCOMPARE(controller.stateName(), QStringLiteral("idle"));
    }

    void exposesTargetLimitsForTheUi()
    {
        FakeSender sender;
        CalibrationController controller{sender};

        QCOMPARE(controller.defaultTargetCo2Ppm(), 425);
        QCOMPARE(controller.minTargetCo2Ppm(), 400);
        QCOMPARE(controller.maxTargetCo2Ppm(), 5000);
    }

    void requestSendsCommandAndWaits()
    {
        FakeSender sender;
        CalibrationController controller{sender};
        QSignalSpy stateSpy(&controller, &CalibrationController::stateChanged);

        QVERIFY(controller.requestCalibration(QStringLiteral("bedroom"), 430));

        QCOMPARE(sender.sendCount, 1);
        QCOMPARE(sender.lastRoom, QStringLiteral("bedroom"));
        QCOMPARE(sender.lastTarget, 430);
        QCOMPARE(controller.state(), CalibrationController::State::Waiting);
        QCOMPARE(controller.stateName(), QStringLiteral("waiting"));
        QCOMPARE(controller.room(), QStringLiteral("bedroom"));
        QCOMPARE(controller.targetCo2Ppm(), 430);
        QVERIFY(stateSpy.count() >= 1);
    }

    void requestWithInvalidTargetIsRejectedWithoutSending()
    {
        FakeSender sender;
        CalibrationController controller{sender};

        QVERIFY(!controller.requestCalibration(QStringLiteral("bedroom"), 399));

        QCOMPARE(sender.sendCount, 0);
        QCOMPARE(controller.state(), CalibrationController::State::Idle);
    }

    void requestThatCannotBeSentReportsSendFailed()
    {
        FakeSender sender;
        sender.sendResult = false;
        CalibrationController controller{sender};

        QVERIFY(!controller.requestCalibration(QStringLiteral("bedroom"), 425));

        QCOMPARE(controller.state(), CalibrationController::State::SendFailed);
        QCOMPARE(controller.stateName(), QStringLiteral("sendFailed"));
    }

    void successfulResultForWaitingRoomSucceeds()
    {
        FakeSender sender;
        CalibrationController controller{sender};
        controller.requestCalibration(QStringLiteral("bedroom"), 425);

        controller.handleResult(QStringLiteral("bedroom"), freshResult(true, -50));

        QCOMPARE(controller.state(), CalibrationController::State::Succeeded);
        QCOMPARE(controller.stateName(), QStringLiteral("succeeded"));
        QCOMPARE(controller.correctionPpm(), -50);
    }

    void failedResultForWaitingRoomFails()
    {
        FakeSender sender;
        CalibrationController controller{sender};
        controller.requestCalibration(QStringLiteral("bedroom"), 425);

        controller.handleResult(QStringLiteral("bedroom"), freshResult(false));

        QCOMPARE(controller.state(), CalibrationController::State::Failed);
        QCOMPARE(controller.stateName(), QStringLiteral("failed"));
    }

    void resultForAnotherRoomIsIgnored()
    {
        FakeSender sender;
        CalibrationController controller{sender};
        controller.requestCalibration(QStringLiteral("bedroom"), 425);

        controller.handleResult(QStringLiteral("living_room"), freshResult(true));

        QCOMPARE(controller.state(), CalibrationController::State::Waiting);
    }

    void staleRetainedResultFromAnEarlierCalibrationIsIgnored()
    {
        // The result topic is retained: (re)subscribing redelivers the last
        // calibration, which must not be mistaken for the one just requested.
        FakeSender sender;
        CalibrationController controller{sender};
        controller.requestCalibration(QStringLiteral("bedroom"), 425);

        controller.handleResult(QStringLiteral("bedroom"),
                                CalibrationResult{QDateTime::currentDateTimeUtc().addDays(-1), 425, true, -10});

        QCOMPARE(controller.state(), CalibrationController::State::Waiting);
    }

    void resultWhileIdleIsIgnored()
    {
        FakeSender sender;
        CalibrationController controller{sender};

        controller.handleResult(QStringLiteral("bedroom"), freshResult(true));

        QCOMPARE(controller.state(), CalibrationController::State::Idle);
    }

    void noResultWithinTimeoutTimesOut()
    {
        FakeSender sender;
        CalibrationController controller{sender, std::chrono::milliseconds{20}};
        controller.requestCalibration(QStringLiteral("bedroom"), 425);

        QTRY_COMPARE(controller.state(), CalibrationController::State::TimedOut);
        QCOMPARE(controller.stateName(), QStringLiteral("timedOut"));
    }

    void lateResultAfterTimeoutIsStillShown()
    {
        FakeSender sender;
        CalibrationController controller{sender, std::chrono::milliseconds{20}};
        controller.requestCalibration(QStringLiteral("bedroom"), 425);
        QTRY_COMPARE(controller.state(), CalibrationController::State::TimedOut);

        controller.handleResult(QStringLiteral("bedroom"), freshResult(true, 12));

        QCOMPARE(controller.state(), CalibrationController::State::Succeeded);
        QCOMPARE(controller.correctionPpm(), 12);
    }

    void resultStopsTimeout()
    {
        FakeSender sender;
        CalibrationController controller{sender, std::chrono::milliseconds{20}};
        controller.requestCalibration(QStringLiteral("bedroom"), 425);
        controller.handleResult(QStringLiteral("bedroom"), freshResult(true));

        QTest::qWait(60);

        QCOMPARE(controller.state(), CalibrationController::State::Succeeded);
    }

    void dismissReturnsToIdle()
    {
        FakeSender sender;
        CalibrationController controller{sender};
        controller.requestCalibration(QStringLiteral("bedroom"), 425);
        controller.handleResult(QStringLiteral("bedroom"), freshResult(true));

        controller.dismiss();

        QCOMPARE(controller.state(), CalibrationController::State::Idle);
    }

    void newRequestReplacesThePreviousOne()
    {
        FakeSender sender;
        CalibrationController controller{sender};
        controller.requestCalibration(QStringLiteral("bedroom"), 425);

        controller.requestCalibration(QStringLiteral("living_room"), 450);

        QCOMPARE(controller.room(), QStringLiteral("living_room"));
        controller.handleResult(QStringLiteral("bedroom"), freshResult(true));
        QCOMPARE(controller.state(), CalibrationController::State::Waiting);
    }

    void unknownRoomHasNoLastCalibration()
    {
        FakeSender sender;
        CalibrationController controller{sender};

        QVERIFY(controller.lastCalibration(QStringLiteral("bedroom")).isEmpty());
    }

    void remembersLastCalibrationPerRoomEvenWithoutARequest()
    {
        // The retained result arrives on every subscribe - that's how the
        // dialog knows a node's last calibration right after startup.
        FakeSender sender;
        CalibrationController controller{sender};
        QSignalSpy spy{&controller, &CalibrationController::lastCalibrationsChanged};
        const QDateTime time = QDateTime::fromString(QStringLiteral("2026-03-12T14:05:00Z"), Qt::ISODate);

        controller.handleResult(QStringLiteral("bedroom"), CalibrationResult{time, 430, true, 35});
        controller.handleResult(QStringLiteral("office"), CalibrationResult{time.addDays(1), 425, false, 0});

        QCOMPARE(spy.count(), 2);
        QCOMPARE(controller.state(), CalibrationController::State::Idle);
        const QVariantMap bedroom = controller.lastCalibration(QStringLiteral("bedroom"));
        QCOMPARE(bedroom.value(QStringLiteral("timestampMs")).toLongLong(), time.toMSecsSinceEpoch());
        QCOMPARE(bedroom.value(QStringLiteral("success")).toBool(), true);
        QCOMPARE(bedroom.value(QStringLiteral("targetCo2Ppm")).toInt(), 430);
        QCOMPARE(bedroom.value(QStringLiteral("correctionPpm")).toInt(), 35);
        QCOMPARE(controller.lastCalibration(QStringLiteral("office")).value(QStringLiteral("success")).toBool(), false);
    }

    void newerResultReplacesLastCalibration()
    {
        FakeSender sender;
        CalibrationController controller{sender};
        const QDateTime time = QDateTime::fromString(QStringLiteral("2026-03-12T14:05:00Z"), Qt::ISODate);

        controller.handleResult(QStringLiteral("bedroom"), CalibrationResult{time, 425, true, 35});
        controller.handleResult(QStringLiteral("bedroom"), CalibrationResult{time.addDays(30), 425, true, -12});

        QCOMPARE(controller.lastCalibration(QStringLiteral("bedroom")).value(QStringLiteral("correctionPpm")).toInt(), -12);
    }

    void redeliveredOlderResultDoesNotReplaceANewerOne()
    {
        FakeSender sender;
        CalibrationController controller{sender};
        const QDateTime time = QDateTime::fromString(QStringLiteral("2026-03-12T14:05:00Z"), Qt::ISODate);
        controller.handleResult(QStringLiteral("bedroom"), CalibrationResult{time, 425, true, -12});

        controller.handleResult(QStringLiteral("bedroom"), CalibrationResult{time.addDays(-30), 425, true, 35});

        QCOMPARE(controller.lastCalibration(QStringLiteral("bedroom")).value(QStringLiteral("correctionPpm")).toInt(), -12);
    }
};

QTEST_MAIN(CalibrationController_test)
#include "CalibrationController_test.moc"
