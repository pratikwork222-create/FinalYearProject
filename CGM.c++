#include <Wire.h>
#include "MAX30100_PulseOximeter.h"

#define I2C_SDA 21   // Default I2C SDA Pin
#define I2C_SCL 22   // Default I2C SCL Pin
#define I2C_FREQ 400000  // 400 kHz

PulseOximeter pox;

void setup() {
    Serial.begin(115200);
    Wire.begin(I2C_SDA, I2C_SCL);
    Wire.setClock(I2C_FREQ);  // Set I2C clock speed to 400 kHz

    if (!pox.begin()) {
        Serial.println("MAX30100 initialization failed!");
        while (1);
    }
    Serial.println("MAX30100 initialized successfully!");
}

void loop() {
    pox.update();
    Serial.print("Heart Rate: ");
    Serial.print(pox.getHeartRate());
    Serial.print(" BPM, SpO2: ");
    Serial.print(pox.getSpO2());
    Serial.println(" %");
    delay(1000);
}
float estimateGlucose(float spo2, float bpm) {
    return 120 - (0.8 * spo2) + (0.5 * bpm);
}

void loop() {
    float bpm = pox.getHeartRate();
    float spo2 = pox.getSpO2();

    if (bpm > 0 && spo2 > 0) {
        float glucose = estimateGlucose(spo2, bpm);
        Serial.print(" BPM: "); Serial.print(bpm);
        Serial.print(" | SpO₂: "); Serial.print(spo2);
        Serial.print(" | Estimated Glucose: "); Serial.print(glucose);
        Serial.println(" mg/dL");
        
        Blynk.virtualWrite(V6, glucose);
    } else {
        Serial.println("MAX30100 not reading BPM/SpO₂.");
    }
}
#include <LiquidCrystal_I2C.h>

#define I2C_ADDR 0x27  // Default I2C address (try 0x3F if 0x27 doesn't work)
#define LCD_COLUMNS 16
#define LCD_ROWS 2

LiquidCrystal_I2C lcd(I2C_ADDR, LCD_COLUMNS, LCD_ROWS);

void setup() {
    Wire.begin(21, 22); // Initialize I2C with SDA=GPIO21, SCL=GPIO22
    lcd.init();         // Initialize the LCD
    lcd.backlight();    // Turn on the LCD backlight
    lcd.setCursor(0, 0);
    lcd.print("Hello, ESP32!");
    lcd.setCursor(0, 1);
    lcd.print("I2C LCD Test");
}

void loop() {
    // No need to update text in this example
}