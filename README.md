# Boiler Control System

An IoT-based boiler temperature control system using NodeMCU (ESP8266) with OLED display, rotary encoder, servo motor, and MAX6675 thermocouple sensor.

## Features

- **Temperature Reading**: Real-time temperature monitoring using MAX6675 thermocouple sensor
- **OLED Display**: 128x64 SSD1306 OLED display with dual font size support
- **Rotary Encoder**: Intuitive temperature setpoint adjustment
- **Servo Control**: Automatic flap control for heating regulation
- **Temperature Update**: Temperature refreshes every 3 seconds for efficiency
- **Setting Mode**: Long press button to enter/exit setting mode

## Hardware Components

- **Microcontroller**: NodeMCU v2 (ESP8266)
- **Thermocouple**: MAX6675 K-type thermocouple amplifier
- **Display**: SSD1306 128x64 OLED (I2C)
- **Servo Motor**: Standard servo (180° control)
- **Encoder**: Rotary encoder with push button

## Pin Configuration

| Component | GPIO | Pin Label | Function |
|-----------|------|-----------|----------|
| OLED SDA | 14 | D6 | I2C Data |
| OLED SCL | 12 | D5 | I2C Clock |
| MAX6675 SCK | 2 | D4 | Serial Clock |
| MAX6675 CS | 0 | D3 | Chip Select |
| MAX6675 SO | 4 | D2 | Serial Output |
| Servo | 5 | D1 | PWM Signal |
| Encoder CLK | 16 | D0 | Clock Signal |
| Encoder DT | 1 | TX | Data Signal |
| Encoder SW | 13 | D7 | Push Button |

## Operation

1. **Normal Mode (RUN)**: Servo automatically adjusts based on temperature deadband (±3°C)
2. **Setting Mode (SET)**: Long press encoder button to adjust target temperature
3. **Temperature Display**: Updates every 3 seconds
4. **Servo States**:
   - 180°: Open flap (when temp < setTemp - 3°C)
   - 90°: Neutral (when temp within ±3°C of setTemp)
   - 0°: Close flap (when temp > setTemp + 3°C)

## Building & Uploading

```bash
# Build the project
platformio run

# Upload to device
platformio run --target upload

# Monitor serial output
platformio device monitor
```

## Libraries Used

- Adafruit SSD1306
- Adafruit GFX Library
- Adafruit BusIO
- Arduino Servo Library

## License

MIT License
