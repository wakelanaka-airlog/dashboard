#include "HistoryRange.h"

QString HistoryRangeUtil::label(HistoryRange range)
{
    switch (range)
    {
    case HistoryRange::TwentyFourHours:
        return QStringLiteral("24H");
    case HistoryRange::SevenDays:
        return QStringLiteral("7D");
    case HistoryRange::ThirtyDays:
        return QStringLiteral("30D");
    }
    return {};
}

namespace
{
    QDateTime flooredToHour(const QDateTime& dt)
    {
        QDateTime floored = dt;
        floored.setTime(QTime(dt.time().hour(), 0, 0));
        return floored;
    }

    QDateTime flooredToDay(const QDateTime& dt)
    {
        QDateTime floored = dt;
        floored.setTime(QTime(0, 0, 0));
        return floored;
    }
}

QPair<QDateTime, QDateTime> HistoryRangeUtil::bounds(HistoryRange range, const QDateTime& now)
{
    QDateTime end;
    QDateTime start;
    switch (range)
    {
    case HistoryRange::TwentyFourHours:
        end = flooredToHour(now);
        start = end.addDays(-1);
        break;
    case HistoryRange::SevenDays:
        end = flooredToDay(now).addDays(1);
        start = end.addDays(-7);
        break;
    case HistoryRange::ThirtyDays:
        end = flooredToDay(now).addDays(1);
        start = end.addDays(-30);
        break;
    }
    return {start, end};
}

HistoryRange HistoryRangeUtil::fromIndex(int index)
{
    switch (index)
    {
    case 0:
        return HistoryRange::TwentyFourHours;
    case 1:
        return HistoryRange::SevenDays;
    default:
        return HistoryRange::ThirtyDays;
    }
}

qint64 HistoryRangeUtil::tickIntervalMs(HistoryRange range)
{
    constexpr qint64 kHourMs = 3600LL * 1000;
    constexpr qint64 kDayMs = 24 * kHourMs;
    switch (range)
    {
    case HistoryRange::TwentyFourHours:
        return 6 * kHourMs;
    case HistoryRange::SevenDays:
        return kDayMs;
    case HistoryRange::ThirtyDays:
        return 5 * kDayMs;
    }
    return kHourMs;
}
