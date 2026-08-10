#pragma once

#include <QDateTime>
#include <QString>
#include <QtGlobal>

enum class HistoryRange
{
    TwentyFourHours,
    SevenDays,
    ThirtyDays,
};

namespace HistoryRangeUtil
{
    QString label(HistoryRange range);

    QPair<QDateTime, QDateTime> bounds(HistoryRange range, const QDateTime& now);

    HistoryRange fromIndex(int index);

    qint64 tickIntervalMs(HistoryRange range);
}
