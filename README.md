# Airlog dashboard

Qt6/QML kiosk UI for the Airlog project: live climate-station readings from
the hub's REST API, plus station liveness over MQTT.

## Screenshots

**Dashboard** shows one tile per climate station with temperature, CO₂, humidity and online status. Three tiles share the screen's width equally; a fourth station would scroll into view (a fade on the right edge then hints at it). The CO₂ value and the tile border turn amber from 1400 ppm and red from 2000 ppm. From 1400 ppm the tile also shows an "Open a window" reminder with how long the CO₂ has been high ("Open a window now" in red from 2000 ppm). It disappears once the CO₂ drops below 1350 ppm, so it doesn't flicker while the value hovers around 1400. It is hidden while the node is offline. While the dashboard itself has no MQTT connection (top bar shows "MQTT OFFLINE"), every tile shows offline, because the room status can't be checked. An arrow next to the CO₂ value shows whether it is rising (amber), falling (green) or steady over the last 10 minutes (a change of at least 50 ppm counts); it appears about 10 minutes after the app starts. Once a window is open, the reminder says "Falling". Humidity turns amber below 30 % (dry air) and above 60 % (mould risk). The top bar shows the outdoor weather (icon, temperature, humidity - fetched from Open-Meteo by the hub, see `../hub/README.md` "Outdoor weather"); it is hidden while there's no reading from the last 90 minutes. While it is shown, the bottom of the dashboard credits Open-Meteo, as its licence (CC BY 4.0) requires. When a room is above 60 % humidity and the CO₂ reminder isn't showing, the tile compares the *absolute* humidity (water per m³) inside and outside: "Ventilate to dry" when the outdoor air is at least 1 g/m³ drier, otherwise a neutral "Outside air is humid". Relative humidity alone would mislead here: cold winter air at 90 % holds far less water than a warm room at 60 %. The advice turns off below 58 %, so it doesn't flicker. The top bar also has a status pill for the REST API next to the MQTT one; while the API is unreachable, the tiles keep their last values and the header says how old they are ("Values from 14:05").

![Dashboard](img/Airlog_dashboard.png)

**History** opens when you tap a tile. It shows a 24H/7D/30D chart per metric. The shaded band spans the lowest to the highest reading in each slice of time (about 2.4 minutes on 24H), so no peak gets averaged away; the dashed line is the average. Dashed reference lines mark 800, 1400 and 2000 ppm on the CO₂ chart, 20 °C on the temperature chart and 30 %/60 % on the humidity chart, whenever those values are within the chart's range. Night hours (22:00–07:00) are shaded on every range, so the night and daily patterns are easy to see. Min and Max are the true extremes of all readings in the range, Avg is their mean.

![History_Co2](img/Airlog_history_co2.png)
![History_Humidity](img/Airlog_history_humidity.png)
![History_Temperature](img/Airlog_history_temperature.png)

**CO₂ calibration** starts when you long-press a tile (only possible while
the node is online). The dialog shows when the node was last calibrated
and by how much. Put the node in fresh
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
