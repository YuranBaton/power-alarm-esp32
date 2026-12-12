#include <Arduino.h>
#include <WiFi.h>
#include <time.h>
#include "secrets.h"


const int outageHour = 18;
const int outageMinute = 0;

const int warningMinutes = 5;

bool warningShown = false;

void setup() {
    Serial.begin(115200);

    Serial.println("\n==============================");
    Serial.println("       POWER ALARM v1");
    Serial.println("==============================");

    WiFi.begin(ssid, password);

    Serial.print("Підключення до Wi-Fi");

    int attempts = 0;

    while (WiFi.status() != WL_CONNECTED && attempts < 30) {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("\nWi-Fi не підключено!");
        return;
    }

    Serial.println("\nWi-Fi підключено!");

    configTzTime(
        "EET-2EEST,M3.5.0/3,M10.5.0/4",
        "pool.ntp.org",
        "time.google.com"
    );

    Serial.println("Очікуємо синхронізації часу...");
}

void loop() {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("Немає Wi-Fi!");
        delay(5000);
        return;
    }

    struct tm timeInfo;

    if (!getLocalTime(&timeInfo, 2000)) {
        Serial.println("Не вдалося отримати час!");
        delay(2000);
        return;
    }

    int currentMinutes =
        timeInfo.tm_hour * 60 + timeInfo.tm_min;

    int outageMinutes =
        outageHour * 60 + outageMinute;

    int warningTime = outageMinutes - warningMinutes;

    Serial.printf(
        "Зараз: %02d:%02d | Відключення: %02d:%02d\n",
        timeInfo.tm_hour,
        timeInfo.tm_min,
        outageHour,
        outageMinute
    );

    if (currentMinutes >= warningTime &&
        currentMinutes < outageMinutes &&
        !warningShown) {

        Serial.println();
        Serial.println("!!! УВАГА !!!");
        Serial.println("ЧЕРЕЗ 5 ХВИЛИН ВИМКНУТЬ СВІТЛО!");
        Serial.println("ЗБЕРЕЖИ ВСЮ РОБОТУ!");
        Serial.println();

        warningShown = true;
    }

    if (currentMinutes >= outageMinutes) {
        Serial.println("Плановий час відключення настав.");
    }

    delay(5000);
}