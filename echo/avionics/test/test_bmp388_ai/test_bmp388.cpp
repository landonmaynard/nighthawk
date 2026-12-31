#include <Adafruit_BMP3XX.h>
#include <Arduino.h>
#include <Wire.h>
#include <cmath>
#include <unity.h>

namespace {
Adafruit_BMP3XX bmp;

void test_bmp388_pressure_and_temperature() {
    const uint8_t addresses[] = {0x76, 0x77};
    bool found = false;
    for (uint8_t address : addresses) {
        Serial.print("Trying BMP388 at 0x");
        Serial.println(address, HEX);
        if (bmp.begin_I2C(address, &Wire)) {
            Serial.print("BMP388 initialized at 0x");
            Serial.println(address, HEX);
            found = true;
            break;
        }
    }
    TEST_ASSERT_TRUE_MESSAGE(found, "BMP388 did not initialize at 0x76 or 0x77");

    constexpr unsigned sampleCount = 5;
    for (unsigned sample = 1; sample <= sampleCount; ++sample) {
        Serial.print("Sample ");
        Serial.print(sample);
        Serial.print(": ");
        if (!bmp.performReading()) {
            Serial.println("read failed");
            TEST_FAIL_MESSAGE("BMP388 performReading() failed");
        }

        Serial.print(bmp.pressure, 2);
        Serial.print(" Pa, ");
        Serial.print(bmp.temperature, 2);
        Serial.println(" deg C");
        TEST_ASSERT_TRUE_MESSAGE(std::isfinite(bmp.pressure), "Pressure is not finite");
        TEST_ASSERT_TRUE_MESSAGE(std::isfinite(bmp.temperature), "Temperature is not finite");

        delay(200);
    }
}
}

void setup() {
    UNITY_BEGIN();
    const unsigned long serialStart = millis();
    while (!Serial && millis() - serialStart < 5000UL) {
        delay(10);
    }
    Wire.begin();
    RUN_TEST(test_bmp388_pressure_and_temperature);
    UNITY_END();
}

void loop() {}
