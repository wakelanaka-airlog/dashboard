# Airlog dashboard

Qt6/QML kiosk UI for the Airlog project: live climate-station readings from
the hub's REST API, plus station liveness over MQTT.

## Screenshots

**Dashboard** shows one tile per climate station with temperature, CO₂, humidity and online status.

![Dashboard](img/Airlog_dashboard.png)

**History** opens when you tap a tile. It shows a 24H/7D/30D chart per metric with min, max and average.

![History](img/Airlog_history.png)

## Build & run

```bash
cp .env.example .env   # set MQTT_* and RESTAPI_* values

cmake -S . -B build
cmake --build build

ctest --test-dir build --output-on-failure

./build/src/airlog
```
