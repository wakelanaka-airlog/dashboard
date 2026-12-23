#pragma once

#include <QTimer>
#include <QVariantList>

#include "ClimateHistoryPoint.h"
#include "ClimateHistoryStats.h"
#include "HistoryValueAxis.h"
#include "HistoryRange.h"
#include "restapi/ClimateHistoryRestClient.h"

class ClimateHistoryController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString room READ room WRITE setRoom NOTIFY roomChanged)
    Q_PROPERTY(int selectedRangeIndex READ selectedRangeIndex NOTIFY selectedRangeIndexChanged)
    Q_PROPERTY(int selectedMetricIndex READ selectedMetricIndex NOTIFY selectedMetricIndexChanged)
    Q_PROPERTY(QVariantList points READ points NOTIFY pointsChanged)
    Q_PROPERTY(double minValue READ minValue NOTIFY statsChanged)
    Q_PROPERTY(double maxValue READ maxValue NOTIFY statsChanged)
    Q_PROPERTY(double avgValue READ avgValue NOTIFY statsChanged)
    Q_PROPERTY(double valueAxisMin READ valueAxisMin NOTIFY statsChanged)
    Q_PROPERTY(double valueAxisMax READ valueAxisMax NOTIFY statsChanged)
    Q_PROPERTY(double valueAxisTickInterval READ valueAxisTickInterval NOTIFY statsChanged)
    Q_PROPERTY(double axisMinMs READ axisMinMs NOTIFY axisChanged)
    Q_PROPERTY(double axisMaxMs READ axisMaxMs NOTIFY axisChanged)
    Q_PROPERTY(int axisTickCount READ axisTickCount NOTIFY axisChanged)

public:
    explicit ClimateHistoryController(RestApiConfig restConfig, QObject* parent = nullptr);

    QString room() const;
    void setRoom(const QString& room);

    int selectedRangeIndex() const;
    Q_INVOKABLE void selectRange(int rangeIndex);

    int selectedMetricIndex() const;
    Q_INVOKABLE void selectMetric(int metricIndex);

    QVariantList points() const;
    double minValue() const;
    double maxValue() const;
    double avgValue() const;
    double valueAxisMin() const;
    double valueAxisMax() const;
    double valueAxisTickInterval() const;
    double axisMinMs() const;
    double axisMaxMs() const;
    int axisTickCount() const;

signals:
    void roomChanged();
    void selectedRangeIndexChanged();
    void selectedMetricIndexChanged();
    void pointsChanged();
    void statsChanged();
    void axisChanged();

private:
    void refresh();
    void updateDerivedData();
    void updateMetricData();

    ClimateHistoryRestClient m_restClient;
    QString m_room;
    int m_selectedRangeIndex = 0;
    int m_selectedMetricIndex = 0;
    QVector<ClimateHistoryPoint> m_points;
    // Derived from m_points (and the selected metric) once per change, not on
    // every property read - QML reads points() on every touch move.
    QVariantList m_pointsList;
    HistoryMetricStats m_stats;
    ValueAxisRange m_valueAxis;
    qint64 m_axisMinMs = 0;
    qint64 m_axisMaxMs = 0;
    QTimer m_pollTimer;
};
