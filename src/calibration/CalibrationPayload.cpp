#include "CalibrationPayload.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QTimeZone>

bool CalibrationPayload::isValidTarget(const int targetCo2Ppm)
{
    return targetCo2Ppm >= kMinTargetCo2Ppm && targetCo2Ppm <= kMaxTargetCo2Ppm;
}

QByteArray CalibrationPayload::commandPayload(const int targetCo2Ppm)
{
    return QByteArray::number(targetCo2Ppm);
}

std::optional<CalibrationResult> CalibrationPayload::parseResult(const QByteArray& json)
{
    const QJsonDocument document = QJsonDocument::fromJson(json);
    if (!document.isObject())
        return std::nullopt;

    const QJsonObject object = document.object();
    const QJsonValue timestamp = object.value(QStringLiteral("timestamp"));
    const QJsonValue success = object.value(QStringLiteral("success"));
    if (!timestamp.isDouble() || !success.isBool())
        return std::nullopt;

    CalibrationResult result;
    result.time = QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(timestamp.toDouble()), QTimeZone::UTC);
    result.targetCo2Ppm = object.value(QStringLiteral("targetCo2Ppm")).toInt();
    result.success = success.toBool();
    result.correctionPpm = result.success ? object.value(QStringLiteral("correctionPpm")).toInt() : 0;
    return result;
}
