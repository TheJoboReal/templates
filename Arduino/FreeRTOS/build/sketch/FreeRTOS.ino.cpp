#line 1 "/home/kasper/Documents/templates/Arduino/FreeRTOS/FreeRTOS.ino"
#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "android_l_battery_64_64_28f.h"
#include "checklist_64_64_28f.h"

// Change to your board's LED pin
#define LED_PIN 2
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// [BEGIN lopaka generated]
#line 18 "/home/kasper/Documents/templates/Arduino/FreeRTOS/FreeRTOS.ino"
void updateAnimations();
#line 23 "/home/kasper/Documents/templates/Arduino/FreeRTOS/FreeRTOS.ino"
void drawAnimation_checklist_64_64_28f(void);
#line 29 "/home/kasper/Documents/templates/Arduino/FreeRTOS/FreeRTOS.ino"
void drawAnimation_android_l_battery_64_64_28f(void);
#line 35 "/home/kasper/Documents/templates/Arduino/FreeRTOS/FreeRTOS.ino"
void drawScreen_1(void);
#line 41 "/home/kasper/Documents/templates/Arduino/FreeRTOS/FreeRTOS.ino"
void blinkTask(void *parameter);
#line 53 "/home/kasper/Documents/templates/Arduino/FreeRTOS/FreeRTOS.ino"
void animationTask(void *parameter);
#line 64 "/home/kasper/Documents/templates/Arduino/FreeRTOS/FreeRTOS.ino"
void serialTask(void *parameter);
#line 71 "/home/kasper/Documents/templates/Arduino/FreeRTOS/FreeRTOS.ino"
void setup();
#line 111 "/home/kasper/Documents/templates/Arduino/FreeRTOS/FreeRTOS.ino"
void loop();
#line 18 "/home/kasper/Documents/templates/Arduino/FreeRTOS/FreeRTOS.ino"
void updateAnimations() {
    checklist_64_64_28f_frame = millis() / 42 % 28;
    android_l_battery_64_64_28f_frame = millis() / 42 % 28;
}

void drawAnimation_checklist_64_64_28f(void) {
    display.fillRect(57, 1, 64, 64, 0);
    display.drawBitmap(57, 1, checklist_64_64_28f_frames[checklist_64_64_28f_frame], 64, 64, 1);
    display.display();
}

void drawAnimation_android_l_battery_64_64_28f(void) {
    display.fillRect(-8, -1, 64, 64, 0);
    display.drawBitmap(-8, -1, android_l_battery_64_64_28f_frames[android_l_battery_64_64_28f_frame], 64, 64, 1);
    display.display();
}

void drawScreen_1(void) {
    display.clearDisplay();
    display.display();
}
// [END lopaka generated]

void blinkTask(void *parameter) {
    pinMode(LED_PIN, OUTPUT);

    while (true) {
        digitalWrite(LED_PIN, HIGH);
        vTaskDelay(pdMS_TO_TICKS(500));

        digitalWrite(LED_PIN, LOW);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void animationTask(void *parameter) {

    drawScreen_1();

    while (true) {
      updateAnimations();
      drawAnimation_checklist_64_64_28f();
      drawAnimation_android_l_battery_64_64_28f();
    }
}

void serialTask(void *parameter) {
    while (true) {
        Serial.println("Hello from FreeRTOS!");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void setup() {
    Serial.begin(115200);

    Wire.begin(5, 4);

    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C, false, false)) {
      Serial.println(F("SSD130664 allocation failed"));
      for(;;);
    }
    delay(2000); // Pause for 2 seconds


    xTaskCreate(
        blinkTask,    // Function
        "Blink",      // Name
        2048,         // Stack size in bytes on ESP32
        NULL,         // Parameters
        1,            // Priority
        NULL          // Task handle
    );

    xTaskCreate(
        animationTask,    // Function
        "animation Task",      // Name
        2048,         // Stack size in bytes on ESP32
        NULL,         // Parameters
        5,            // Priority
        NULL          // Task handle
    );

    xTaskCreate(
        serialTask,
        "Serial",
        2048,
        NULL,
        1,
        NULL
    );
}

void loop() {
    // Arduino's loop also runs in a FreeRTOS task.
}

