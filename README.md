# Airlog dashboard

Qt6/QML kiosk UI for the Airlog project: live climate-station readings from
the hub's REST API, plus station liveness over MQTT.

## Screenshots

**Dashboard** shows one tile per climate station with temperature, CO₂, humidity and online status.

![Dashboard](img/Airlog_dashboard.png)

**History** opens when you tap a tile. It shows a 24H/7D/30D chart per metric with min, max and average.

![History](img/Airlog_history.png)

**CO₂ calibration** starts when you long-press a tile (only possible while
the node is online). Put the node in fresh
air (open window or outside) for at least 5 minutes, set the target (default
425 ppm, outdoor air) and tap *Start calibration*. A banner at the bottom shows
progress and tells you when the node is calibrated and can go back to its
room. See `../air-node/README.md` ("CO2 forced recalibration") for when to
calibrate.

## Build & run

```bash
cp .env.example .env   # set MQTT_* and RESTAPI_* values

cmake -S . -B build
cmake --build build

ctest --test-dir build --output-on-failure

./build/src/airlog
```
