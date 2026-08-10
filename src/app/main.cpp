#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QUrl>

#include "env/DotEnvLoader.h"
#include "history/ClimateHistoryController.h"
#include "models/ClimateStationsController.h"
#include "models/ClimateStationsModel.h"
#include "mqtt/MqttConnectionMonitor.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    DotEnvLoader::loadFile(QStringLiteral(".env"));

    ClimateStationsModel climateStationsModel;

    MqttConnectionMonitor mqttConnectionMonitor(MqttBrokerConfig::fromEnvironment());
    mqttConnectionMonitor.start();

    ClimateStationsController climateStationsController(RestApiConfig::fromEnvironment(), mqttConnectionMonitor,
                                                        climateStationsModel);
    climateStationsController.start();

    ClimateHistoryController climateHistoryController(RestApiConfig::fromEnvironment());

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("climateStationsModel", &climateStationsModel);
    engine.rootContext()->setContextProperty("mqttConnectionMonitor", &mqttConnectionMonitor);
    engine.rootContext()->setContextProperty("climateHistoryController", &climateHistoryController);

    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
        []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);
    engine.load(QUrl(QStringLiteral("qrc:/Airlog/Dashboard/Main.qml")));

    return app.exec();
}
