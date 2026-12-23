#include <QSignalSpy>
#include <QTest>

#include "restapi/RestApiStatus.h"

class RestApiStatus_test : public QObject
{
    Q_OBJECT

private slots:
    void startsOfflineWithoutASuccess()
    {
        // Like the MQTT pill: offline until proven reachable.
        const RestApiStatus status;
        QCOMPARE(status.online(), false);
        QCOMPARE(status.lastSuccessMs(), 0);
    }

    void successfulFetchIsOnlineAndRemembersItsTime()
    {
        RestApiStatus status;
        QSignalSpy spy{&status, &RestApiStatus::changed};
        const QDateTime time = QDateTime::fromString(QStringLiteral("2026-12-22T14:05:00Z"), Qt::ISODate);

        status.recordSuccess(time);

        QCOMPARE(status.online(), true);
        QCOMPARE(status.lastSuccessMs(), time.toMSecsSinceEpoch());
        QCOMPARE(spy.count(), 1);
    }

    void failedFetchIsOfflineButKeepsTheLastSuccess()
    {
        RestApiStatus status;
        const QDateTime time = QDateTime::fromString(QStringLiteral("2026-12-22T14:05:00Z"), Qt::ISODate);
        status.recordSuccess(time);
        QSignalSpy spy{&status, &RestApiStatus::changed};

        status.recordFailure();

        QCOMPARE(status.online(), false);
        QCOMPARE(status.lastSuccessMs(), time.toMSecsSinceEpoch());
        QCOMPARE(spy.count(), 1);
    }

    void repeatedFailureDoesNotSignalAgain()
    {
        RestApiStatus status;
        status.recordFailure();
        QSignalSpy spy{&status, &RestApiStatus::changed};

        status.recordFailure();

        QCOMPARE(spy.count(), 0);
    }

    void recoversOnTheNextSuccess()
    {
        RestApiStatus status;
        status.recordSuccess(QDateTime::currentDateTimeUtc());
        status.recordFailure();

        status.recordSuccess(QDateTime::currentDateTimeUtc());

        QCOMPARE(status.online(), true);
    }
};

QTEST_MAIN(RestApiStatus_test)
#include "RestApiStatus_test.moc"
