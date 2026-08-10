#include "RestApiConfig.h"

RestApiConfig RestApiConfig::fromEnvironment()
{
    RestApiConfig config;

    QString url = qEnvironmentVariable("RESTAPI_URL").trimmed();
    while (url.endsWith(QLatin1Char('/')))
        url.chop(1);
    config.baseUrl = url;

    config.apiKey = qEnvironmentVariable("RESTAPI_API_KEY");
    return config;
}
