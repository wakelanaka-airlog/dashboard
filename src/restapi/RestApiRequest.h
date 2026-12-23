#pragma once

#include <functional>

#include <QByteArray>
#include <QNetworkRequest>
#include <QStringList>
#include <QUrlQuery>

#include "RestApiConfig.h"

class QNetworkAccessManager;
class QObject;

// Shared request handling for the hub REST API clients.
namespace RestApiRequest
{
    // A hanging REST API must not keep requests open forever (they would pile
    // up with every poll).
    constexpr int kTimeoutMs = 10000;

    // {baseUrl}/{segment}/{segment}...?{query} with every path segment
    // percent-encoded (a room name can't change the path or start a query),
    // the X-API-Key header and kTimeoutMs.
    QNetworkRequest build(const RestApiConfig& config, const QStringList& pathSegments,
                          const QUrlQuery& query = {});

    // GETs `request`; calls onBody with the body on success, otherwise logs
    // the error and calls onFailure (HTTP error, unreachable, timeout).
    // Callbacks run in `context`'s thread and not at all once it's gone.
    void get(QNetworkAccessManager& manager, const QNetworkRequest& request, QObject* context,
             std::function<void(const QByteArray&)> onBody, std::function<void()> onFailure);
}
