#include <QTest>

#include "models/MockClimateStationsProvider.h"

class MockClimateStationsProvider_test : public QObject
{
    Q_OBJECT

private slots:
    void fetchAllReturnsFourStations()
    {
        MockClimateStationsProvider provider;
        QCOMPARE(provider.fetchAll().size(), 4);
    }

    void fetchAllIncludesAnOfflineStation()
    {
        MockClimateStationsProvider provider;
        const auto stations = provider.fetchAll();
        const bool anyOffline = std::any_of(stations.cbegin(), stations.cend(),
                                            [](const ClimateStation& s) { return !s.online; });
        QVERIFY(anyOffline);
    }
};

QTEST_MAIN(MockClimateStationsProvider_test)
#include "MockClimateStationsProvider_test.moc"
