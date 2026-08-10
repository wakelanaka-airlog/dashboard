#pragma once

#include <QString>

struct RestApiConfig
{
    QString baseUrl;
    QString apiKey;

    bool isValid() const { return !baseUrl.isEmpty(); }

    static RestApiConfig fromEnvironment();
};
