#pragma once

#include <QDateTime>

// One metric within one REST API history bucket: the average and the true
// lowest/highest raw reading in that bucket.
struct HistoryBucketValue
{
    double avg = 0.0;
    double min = 0.0;
    double max = 0.0;

    static HistoryBucketValue single(const double value) { return {value, value, value}; }
};

// One time bucket of a room's history, as returned by the REST API.
struct ClimateHistoryPoint
{
    QDateTime time;
    HistoryBucketValue temperatureC;
    HistoryBucketValue co2Ppm;
    HistoryBucketValue humidityPct;
    int sampleCount = 1; // raw readings in the bucket, weights the overall average
};
