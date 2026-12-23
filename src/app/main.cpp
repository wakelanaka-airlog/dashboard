#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQmlExtensionPlugin>
#include <QUrl>

#include "app/TouchInput.h"
#include "calibration/CalibrationController.h"
#include "env/DotEnvLoader.h"
#include "history/ClimateHistoryController.h"
#include "models/ClimateStationsController.h"
#include "outdoor/OutdoorWeatherController.h"
#include "models/ClimateStationsModel.h"
#include "mqtt/MqttConnectionMonitor.h"

Q_IMPORT_QML_PLUGIN(AirlogDashboardPlugin)

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    TouchInput::apply();

    DotEnvLoader::loadFile(QStringLiteral(".env"));

    ClimateStationsModel climateStationsModel;

    MqttConnectionMonitor mqttConnectionMonitor(MqttBrokerConfig::fromEnvironment());
    mqttConnectionMonitor.start();

    OutdoorWeatherController outdoorWeather(RestApiConfig::fromEnvironment());
    outdoorWeather.start();

    ClimateStationsController climateStationsController(RestApiConfig::fromEnvironment(), mqttConnectionMonitor,
                                                        outdoorWeather, climateStationsModel);
    climateStationsController.start();

    ClimateHistoryController climateHistoryController(RestApiConfig::fromEnvironment());

    CalibrationController calibrationController(mqttConnectionMonitor);
    QObject::connect(&mqttConnectionMonitor, &MqttConnectionMonitor::calibrationResultReceived,
                     &calibrationController, &CalibrationController::handleResult);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("climateStationsModel", &climateStationsModel);
    engine.rootContext()->setContextProperty("mqttConnectionMonitor", &mqttConnectionMonitor);
    engine.rootContext()->setContextProperty("climateHistoryController", &climateHistoryController);
    engine.rootContext()->setContextProperty("calibrationController", &calibrationController);
    engine.rootContext()->setContextProperty("restApiStatus", &climateStationsController.restApiStatus());
    engine.rootContext()->setContextProperty("outdoorWeather", &outdoorWeather);

    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
        []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);
    engine.loadFromModule("Airlog.Dashboard", "Main");

    return app.exec();
}
