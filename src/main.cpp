#include <Arduino.h>
/**
 * @file main.cpp
 * @brief Embedded RGB LED Control (Digital + PWM)
 * @author Sumit
 * @date 2026-02-20
 *
 * @details
 * Controls an RGB LED using two modes:
 *  - Digital mode: simple ON/OFF for the Red channel to demonstrate digital control.
 *  - Analog (PWM) mode: smooth PWM cross-fade across the RGB channels to demonstrate
 *    brightness control using analogWrite().
 *
 * Hardware assumptions:
 *  - Common cathode RGB LED connected to digital PWM-capable pins on the board.
 *  - RED -> pin 9, GREEN -> pin 10, BLUE -> pin 11.
 *
 * Usage:
 *  - Upload to an Arduino-compatible board. The sketch will blink the red LED using
 *    digital writes, then run a PWM cross-fade sequence for all three channels.
 */

// Pin assignments (PWM-capable pins)
const uint8_t RED_PIN = 9;
const uint8_t GREEN_PIN = 10;
const uint8_t BLUE_PIN = 11;

void setup() {
    // Initialize Serial communication for status messages
    Serial.begin(9600);

    // Configure RGB pins as outputs
    pinMode(RED_PIN, OUTPUT);
    pinMode(GREEN_PIN, OUTPUT);
    pinMode(BLUE_PIN, OUTPUT);

    // Print initialization message
    Serial.print("RGB PWM Demo initialized. Pins -> R=");
    Serial.print(RED_PIN);
    Serial.print(" G=");
    Serial.print(GREEN_PIN);
    Serial.print(" B=");
    Serial.println(BLUE_PIN);
}

void loop() {
    // -------- DIGITAL MODE --------
    // Turn ON red (digital HIGH)
    digitalWrite(RED_PIN, HIGH);
    delay(300);

    // Turn OFF red
    digitalWrite(RED_PIN, LOW);
    delay(300);

    // -------- ANALOG (PWM) MODE --------
    // Smooth cross-fade: ramp up then ramp down
    for (int i = 0; i <= 255; i += 5) {
        analogWrite(RED_PIN, i);               // increasing red
        analogWrite(GREEN_PIN, 255 - i);       // decreasing green
        analogWrite(BLUE_PIN, (i / 2));        // partial blue for variety
        delay(10);
    }

    for (int i = 255; i >= 0; i -= 5) {
        analogWrite(RED_PIN, i);
        analogWrite(GREEN_PIN, 255 - i);
        analogWrite(BLUE_PIN, (i / 2));
        delay(10);
    }
}
