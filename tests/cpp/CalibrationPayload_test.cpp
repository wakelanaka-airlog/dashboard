#include <QTest>

#include "calibration/CalibrationPayload.h"

class CalibrationPayload_test : public QObject
{
    Q_OBJECT

private slots:
    void defaultTargetIsOutdoorAir()
    {
        QCOMPARE(CalibrationPayload::kDefaultTargetCo2Ppm, 425);
    }

    void acceptsTargetsWithinScd41SpecifiedRange()
    {
        // Same range air-node's parseCalibrationCommandPayload() accepts.
        QVERIFY(CalibrationPayload::isValidTarget(400));
        QVERIFY(CalibrationPayload::isValidTarget(425));
        QVERIFY(CalibrationPayload::isValidTarget(5000));
        QVERIFY(!CalibrationPayload::isValidTarget(399));
        QVERIFY(!CalibrationPayload::isValidTarget(5001));
    }

    void commandPayloadIsPlainDecimalPpm()
    {
        QCOMPARE(CalibrationPayload::commandPayload(430), QByteArray("430"));
    }

    void parsesSuccessfulResult()
    {
        const auto result = CalibrationPayload::parseResult(
            R"({"timestamp":1738156800000,"targetCo2Ppm":425,"success":true,"correctionPpm":-50})");

        QVERIFY(result.has_value());
        QCOMPARE(result->time, QDateTime::fromMSecsSinceEpoch(1738156800000LL, QTimeZone::UTC));
        QCOMPARE(result->targetCo2Ppm, 425);
        QCOMPARE(result->success, true);
        QCOMPARE(result->correctionPpm, -50);
    }

    void parsesFailedResultWithNullCorrection()
    {
        const auto result = CalibrationPayload::parseResult(
            R"({"timestamp":1000,"targetCo2Ppm":430,"success":false,"correctionPpm":null})");

        QVERIFY(result.has_value());
        QCOMPARE(result->success, false);
        QCOMPARE(result->correctionPpm, 0);
    }

    void rejectsMalformedJson()
    {
        QVERIFY(!CalibrationPayload::parseResult("not json").has_value());
        QVERIFY(!CalibrationPayload::parseResult("[]").has_value());
    }

    void rejectsResultMissingRequiredFields()
    {
        QVERIFY(!CalibrationPayload::parseResult(R"({"targetCo2Ppm":425,"success":true})").has_value());
        QVERIFY(!CalibrationPayload::parseResult(R"({"timestamp":1000,"targetCo2Ppm":425})").has_value());
    }
};

QTEST_MAIN(CalibrationPayload_test)
#include "CalibrationPayload_test.moc"
