#include <QSignalSpy>
#include <QTest>

#include "mqtt/MqttConnectionMonitor.h"

class MqttConnectionMonitor_test : public QObject
{
    Q_OBJECT

private slots:
    void connectAcceptedIsTrueOnlyForSuccessReasonCode()
    {
        QCOMPARE(MqttConnectionMonitor::connectAccepted(0), true);
        QCOMPARE(MqttConnectionMonitor::connectAccepted(1), false);
        QCOMPARE(MqttConnectionMonitor::connectAccepted(5), false);
    }

    void startsOffline()
    {
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};
        QCOMPARE(monitor.online(), false);
    }

    void startWithoutHostConfiguredStaysOfflineAndDoesNotCrash()
    {
        MqttConnectionMonitor monitor{MqttBrokerConfig{}};
        QSignalSpy onlineSpy(&monitor, &MqttConnectionMonitor::onlineChanged);

        monitor.start();

        QCOMPARE(monitor.online(), false);
        QCOMPARE(onlineSpy.count(), 0);
    }
};

QTEST_MAIN(MqttConnectionMonitor_test)
#include "MqttConnectionMonitor_test.moc"
