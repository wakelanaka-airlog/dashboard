#include "RestApiRequest.h"

#include <QDebug>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QUrl>
#include <utility>

QNetworkRequest RestApiRequest::build(const RestApiConfig& config, const QStringList& pathSegments,
                                      const QUrlQuery& query)
{
    QByteArray encoded = QUrl(config.baseUrl).toEncoded();
    while (encoded.endsWith('/'))
        encoded.chop(1);
    for (const QString& segment : pathSegments)
        encoded += '/' + QUrl::toPercentEncoding(segment);

    QUrl url = QUrl::fromEncoded(encoded, QUrl::StrictMode);
    if (!query.isEmpty())
        url.setQuery(query);

    QNetworkRequest request{url};
    if (!config.apiKey.isEmpty())
        request.setRawHeader("X-API-Key", config.apiKey.toUtf8());
    request.setTransferTimeout(kTimeoutMs);
    return request;
}

void RestApiRequest::get(QNetworkAccessManager& manager, const QNetworkRequest& request, QObject* context,
                         std::function<void(const QByteArray&)> onBody, std::function<void()> onFailure)
{
    QNetworkReply* reply = manager.get(request);
    QObject::connect(reply, &QNetworkReply::finished, context,
                     [reply, onBody = std::move(onBody), onFailure = std::move(onFailure)]
                     {
                         reply->deleteLater();
                         if (reply->error() != QNetworkReply::NoError)
                         {
                             // The URL carries no secret (the API key is a header).
                             qWarning() << "REST API: GET" << reply->url().path() << "failed:"
                                 << reply->errorString();
                             onFailure();
                             return;
                         }
                         onBody(reply->readAll());
                     });
}
