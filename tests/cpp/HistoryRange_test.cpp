#include <QTest>

#include "history/HistoryRange.h"

class HistoryRange_test : public QObject
{
    Q_OBJECT

private slots:
    void labelsMatchMockupButtons()
    {
        QCOMPARE(HistoryRangeUtil::label(HistoryRange::TwentyFourHours), QStringLiteral("24H"));
        QCOMPARE(HistoryRangeUtil::label(HistoryRange::SevenDays), QStringLiteral("7D"));
        QCOMPARE(HistoryRangeUtil::label(HistoryRange::ThirtyDays), QStringLiteral("30D"));
    }

    static QDateTime sampleNow()
    {
        return QDateTime(QDate(2026, 8, 10), QTime(18, 37, 22, 500), Qt::UTC);
    }

    void twentyFourHoursEndsAtTheFullHour()
    {
        const QDateTime expectedEnd(QDate(2026, 8, 10), QTime(18, 0, 0), Qt::UTC);
        QCOMPARE(HistoryRangeUtil::bounds(HistoryRange::TwentyFourHours, sampleNow()).second, expectedEnd);
    }

    void twentyFourHoursStartsOneDayBeforeItsFlooredEnd()
    {
        const QDateTime expectedStart(QDate(2026, 8, 9), QTime(18, 0, 0), Qt::UTC);
        QCOMPARE(HistoryRangeUtil::bounds(HistoryRange::TwentyFourHours, sampleNow()).first, expectedStart);
    }

    void sevenDaysEndsAtTheFullDay()
    {
        const QDateTime expectedEnd(QDate(2026, 8, 10), QTime(0, 0, 0), Qt::UTC);
        QCOMPARE(HistoryRangeUtil::bounds(HistoryRange::SevenDays, sampleNow()).second, expectedEnd);
    }

    void sevenDaysStartsSevenDaysBeforeItsFlooredEnd()
    {
        const QDateTime expectedStart(QDate(2026, 8, 3), QTime(0, 0, 0), Qt::UTC);
        QCOMPARE(HistoryRangeUtil::bounds(HistoryRange::SevenDays, sampleNow()).first, expectedStart);
    }

    void thirtyDaysEndsAtTheFullDay()
    {
        const QDateTime expectedEnd(QDate(2026, 8, 10), QTime(0, 0, 0), Qt::UTC);
        QCOMPARE(HistoryRangeUtil::bounds(HistoryRange::ThirtyDays, sampleNow()).second, expectedEnd);
    }

    void thirtyDaysStartsThirtyDaysBeforeItsFlooredEnd()
    {
        const QDateTime expectedStart(QDate(2026, 7, 11), QTime(0, 0, 0), Qt::UTC);
        QCOMPARE(HistoryRangeUtil::bounds(HistoryRange::ThirtyDays, sampleNow()).first, expectedStart);
    }

    void fromIndexMapsZeroToTwoInMockupOrder()
    {
        QCOMPARE(HistoryRangeUtil::fromIndex(0), HistoryRange::TwentyFourHours);
        QCOMPARE(HistoryRangeUtil::fromIndex(1), HistoryRange::SevenDays);
        QCOMPARE(HistoryRangeUtil::fromIndex(2), HistoryRange::ThirtyDays);
    }
};

QTEST_MAIN(HistoryRange_test)
#include "HistoryRange_test.moc"
