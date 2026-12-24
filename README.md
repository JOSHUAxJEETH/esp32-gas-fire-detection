# ESP32 Gas & Fire Detection System

Detects gas and flame, shows temperature and humidity on an LCD,
and alerts using LEDs, a buzzer and a relay-controlled fan.

## Components
ESP32, MQ gas sensor, flame sensor, DHT11, 16x2 I2C LCD,
relay module, fan, 3 LEDs, buzzer

## Pin Connections
| Part         | GPIO       |
|--------------|------------|
| DHT11        | 4          |
| Flame sensor | 33         |
| MQ sensor    | 34         |
| LEDs (G/Y/R) | 27, 26, 25 |
| Buzzer       | 14         |
| Relay        | 32         |
| LCD SDA/SCL  | 21, 22     |

## Libraries
DHT sensor library, LiquidCrystal I2C

## Future Improvements
- Give fire alerts priority over gas alerts
- Turn the fan off during a fire
- Fit the alert messages to the 16-character LCD
- Add Wi-Fi phone notifications
