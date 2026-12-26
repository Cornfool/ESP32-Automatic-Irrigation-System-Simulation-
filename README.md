# ESP32 Automatic Irrigation System (Simulation)

An ESP32 controller that waters a plant based on soil moisture and time of day. This is a **simulation** built in [Velxio](https://velxio.dev/fauzan-rizky-alamsyah-te25/esp32-led-blink/); it has not been built on physical hardware.

![Circuit running in Velxio](screenshot.png)

## Control rules

- Soil moisture is read every 3 seconds.
- The pump starts when moisture is below 35% and the time is 06:00-08:59 or 16:00-17:59.
- The pump stops when moisture reaches 60%.
- After each run there is a 10-minute pause, so water can soak in.
- If the pump runs for 5 minutes without reaching 60%, it stops, the buzzer beeps every 5 seconds and the LCD shows `Cek air/sensor!` ("check water/sensor"). The pump stays locked until moisture reaches 60% or the board is reset.

## Indicators

- RGB LED blue: pump running.
- RGB LED green: target reached, during the pause.
- RGB LED red: pump off (idle or alarm).
- LCD: time, moisture and pump status. LCD text is in Indonesian.

## Components and pins

- Soil moisture sensor (analog): GPIO 34
- Relay, switching a DC motor that stands in for the pump (separate 5 V supply): GPIO 27
- Buzzer: GPIO 19
- RGB LED with 220 ohm resistors: R 26, G 25, B 33
- DS3231 RTC and 16x2 I2C LCD: SDA 21, SCL 22

Libraries: see `libraries.txt`.

## Running it

1. Import the project files into Velxio and start the simulation.
2. Lower the soil moisture value to trigger watering.
3. Outside the two time windows the pump will not start. To test at any time, set `ABAIKAN_JADWAL = true` in `sketch.ino`.

## Limitations

- Sensor calibration (`SOIL_KERING`, `SOIL_BASAH`) is set for the simulator and must be measured again on a real sensor.
- A disconnected sensor that reads 0 is treated as wet soil, so the pump never starts and no alarm is raised.
- No data logging; readings only go to the serial monitor.
- On real hardware, many LCD1602 I2C modules need 5 V and level shifting.
