#include <QNetworkAccessManager>
#include <QSignalSpy>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTest>
#include <QUrlQuery>

#include "restapi/RestApiRequest.h"

namespace
{
    const RestApiConfig kConfig{QStringLiteral("http://hub.local:8000"), QStringLiteral("secret")};
}

class RestApiRequest_test : public QObject
{
    Q_OBJECT

private slots:
    void buildsUrlFromBaseAndPath()
    {
        const QNetworkRequest request = RestApiRequest::build(kConfig, {QStringLiteral("rooms"), QStringLiteral("latest")});
        QCOMPARE(request.url(), QUrl(QStringLiteral("http://hub.local:8000/rooms/latest")));
    }

    void encodesEachPathSegment()
    {
        // A room name must not be able to change the path or start a query.
        const QNetworkRequest request = RestApiRequest::build(
            kConfig, {QStringLiteral("rooms"), QStringLiteral("a?b/c d"), QStringLiteral("history")});
        QCOMPARE(request.url().toString(QUrl::FullyEncoded),
                 QStringLiteral("http://hub.local:8000/rooms/a%3Fb%2Fc%20d/history"));
        QVERIFY(!request.url().hasQuery());
    }

    void addsQuery()
    {
        QUrlQuery query;
        query.addQueryItem(QStringLiteral("limit"), QStringLiteral("10"));
        const QNetworkRequest request = RestApiRequest::build(kConfig, {QStringLiteral("x")}, query);
        QCOMPARE(request.url().query(), QStringLiteral("limit=10"));
    }

    void sendsTheApiKey()
    {
        QCOMPARE(RestApiRequest::build(kConfig, {QStringLiteral("x")}).rawHeader("X-API-Key"), QByteArray("secret"));
        const RestApiConfig noKey{QStringLiteral("http://hub.local:8000"), QString()};
        QVERIFY(!RestApiRequest::build(noKey, {QStringLiteral("x")}).hasRawHeader("X-API-Key"));
    }

    void setsATransferTimeout()
    {
        // Without one, a hanging REST API keeps every request open forever.
        QCOMPARE(RestApiRequest::build(kConfig, {QStringLiteral("x")}).transferTimeout(),
                 RestApiRequest::kTimeoutMs);
        QVERIFY(RestApiRequest::kTimeoutMs > 0);
    }

    void getReportsFailureWhenTheServerNeverAnswers()
    {
        QTcpServer silent;
        QVERIFY(silent.listen(QHostAddress::LocalHost));
        const RestApiConfig config{QStringLiteral("http://127.0.0.1:%1").arg(silent.serverPort()), QString()};
        QNetworkRequest request = RestApiRequest::build(config, {QStringLiteral("x")});
        request.setTransferTimeout(200);
        QNetworkAccessManager manager;
        bool failed = false;
        bool succeeded = false;

        RestApiRequest::get(manager, request, this, [&](const QByteArray&) { succeeded = true; },
                            [&] { failed = true; });

        QTRY_VERIFY_WITH_TIMEOUT(failed, 5000);
        QVERIFY(!succeeded);
    }

    void getDeliversTheBodyOnSuccess()
    {
        QTcpServer server;
        QVERIFY(server.listen(QHostAddress::LocalHost));
        connect(&server, &QTcpServer::newConnection, this, [&server] {
            QTcpSocket* socket = server.nextPendingConnection();
            connect(socket, &QTcpSocket::readyRead, socket, [socket] {
                socket->readAll();
                socket->write("HTTP/1.1 200 OK\r\nContent-Length: 2\r\nConnection: close\r\n\r\n{}");
                socket->disconnectFromHost();
            });
        });
        const RestApiConfig config{QStringLiteral("http://127.0.0.1:%1").arg(server.serverPort()), QString()};
        QNetworkAccessManager manager;
        QByteArray body;
        bool failed = false;

        RestApiRequest::get(manager, RestApiRequest::build(config, {QStringLiteral("x")}), this,
                            [&](const QByteArray& data) { body = data; }, [&] { failed = true; });

        QTRY_COMPARE_WITH_TIMEOUT(body, QByteArray("{}"), 5000);
        QVERIFY(!failed);
    }
};

QTEST_MAIN(RestApiRequest_test)
#include "RestApiRequest_test.moc"
