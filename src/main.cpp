#include <Arduino.h>
#include <Servo.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Simple MAX6675 Thermocouple Reader Implementation
class MAX6675 {
public:
  int SCK, CS, SO;
  
  MAX6675(int sck, int cs, int so) : SCK(sck), CS(cs), SO(so) {
    pinMode(SCK, OUTPUT);
    pinMode(CS, OUTPUT);
    pinMode(SO, INPUT);
    digitalWrite(CS, HIGH);
  }
  
  float readCelsius() {
    digitalWrite(CS, LOW);
    delayMicroseconds(1);
    
    uint16_t data = 0;
    for (int i = 0; i < 16; i++) {
      digitalWrite(SCK, HIGH);
      delayMicroseconds(6);
      data = (data << 1) | digitalRead(SO);
      digitalWrite(SCK, LOW);
      delayMicroseconds(6);
    }
    
    digitalWrite(CS, HIGH);
    
    // Extract temperature from upper 12 bits (D15-D4)
    data >>= 4;
    float celsius = data * 0.25;  // Each bit = 0.25°C
    return celsius;
  }
};

// ---------------- OLED ----------------
#define OLED_SDA 14   // D6
#define OLED_SCL 12   // D5
#define OLED_ADDR 0x3C
Adafruit_SSD1306 display(128, 64, &Wire);

// ---------------- MAX6675 ----------------
// Pins: D4 / D3 / D2
int thermoSCK = 2;   // D4 (GPIO2)
int thermoCS  = 0;   // D3 (GPIO0)
int thermoSO  = 4;   // D2 (GPIO4)
MAX6675 thermocouple(thermoSCK, thermoCS, thermoSO);

// ---------------- Servo ----------------
Servo flapServo;
int servoPin = 5;  // D1 (GPIO5)
int servoAngle = 0;

// ---------------- Encoder ----------------
// CLK: D0 / DT: TX / SW: D7
int pinCLK = 16;  // D0 (GPIO16)
int pinDT  = 1;   // TX (GPIO1)
int pinSW  = 13;  // D7 (GPIO13)

int lastCLK = HIGH;
bool settingMode = false;
unsigned long buttonPressTime = 0;

// ---------------- Temperature Logic ----------------
float setTemp = 30.0;   // 默认设定温度
float currentTemp = 0.0;
unsigned long lastTempUpdate = 0;

void setup() {
  Serial.begin(115200);

  // OLED
  Wire.begin(OLED_SDA, OLED_SCL);
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);

  // Servo
  flapServo.attach(servoPin);
  flapServo.write(0);

  // Encoder
  pinMode(pinCLK, INPUT_PULLUP);
  pinMode(pinDT, INPUT_PULLUP);
  pinMode(pinSW, INPUT_PULLUP);
  lastCLK = digitalRead(pinCLK);

  // MAX6675 warm-up
  delay(500);
}

void updateEncoder() {
  int clkState = digitalRead(pinCLK);
  if (clkState != lastCLK && clkState == LOW) {
    if (digitalRead(pinDT) == LOW) {
      setTemp++;
    } else {
      setTemp--;
    }
    if (setTemp < 0) setTemp = 0;
    if (setTemp > 100) setTemp = 100;
  }
  lastCLK = clkState;

  // 按键长按进入设置模式
  if (digitalRead(pinSW) == LOW) {
    if (buttonPressTime == 0) buttonPressTime = millis();
    if (millis() - buttonPressTime > 800) {
      settingMode = !settingMode;
      delay(300);
    }
  } else {
    buttonPressTime = 0;
  }
}

void updateServo() {
  if (currentTemp < setTemp - 3) {
    servoAngle = 180;  // Open flap to increase heat
  } else if (currentTemp > setTemp + 3) {
    servoAngle = 0;    // Close flap to decrease heat
  } else {
    servoAngle = 90;   // Neutral position within deadband
  }
  flapServo.write(servoAngle);
}

void updateOLED() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print("TMP:");
  display.print(currentTemp, 1);
  display.drawCircle(display.getCursorX() + 2, display.getCursorY() + 2, 2, SSD1306_WHITE);
  display.setCursor(display.getCursorX() + 8, display.getCursorY());
  display.println("C");

  display.print("SET:");
  display.print(setTemp, 1);
  display.drawCircle(display.getCursorX() + 2, display.getCursorY() + 2, 2, SSD1306_WHITE);
  display.setCursor(display.getCursorX() + 8, display.getCursorY());
  display.println("C");

  display.print("Servo:");
  display.println(servoAngle);

  display.print("Mode: ");
  display.println(settingMode ? "SET" : "RUN");

  display.display();
}

void loop() {
  unsigned long now = millis();
  if (now - lastTempUpdate >= 3000) {
    currentTemp = thermocouple.readCelsius();
    lastTempUpdate = now;
  }

  updateEncoder();

  if (!settingMode) {
    updateServo();
  }

  updateOLED();

  delay(100);
}