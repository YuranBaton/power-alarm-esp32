#include <Arduino.h>
#include <WiFi.h>
#include <time.h>
#include "secrets.h"
#include "lcd128_32_io.h"
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

lcd display(21, 22);

const int outageHour = 19;
const int outageMinute = 0;

const int warningMinutes = 5;

bool warningShown = false;

void testDownloadSchedule() {
    WiFiClientSecure client;

    // Тимчасово вимикаємо перевірку сертифіката
    // Лише для першого тесту!
    client.setInsecure();

    HTTPClient https;

    const char* url =
        "https://raw.githubusercontent.com/yaroslav2901/OE_OUTAGE_DATA/main/data/Prykarpattiaoblenerho.json";

    Serial.println("Завантажуємо графік...");

    if (https.begin(client, url)) {
        int httpCode = https.GET();

        Serial.printf("HTTP код: %d\n", httpCode);

        if (httpCode == HTTP_CODE_OK) {
            String payload = https.getString();

            JsonDocument doc;

            DeserializationError error = deserializeJson(doc, payload);
                    
            if (error) {
                Serial.print("Помилка JSON: ");
                Serial.println(error.c_str());
                https.end();
                return;
            }
            Serial.print("Є розділ plan? ");
            Serial.println(doc.containsKey("plan") ? "YES" : "NO");
                    
            Serial.print("Є розділ fact? ");
            Serial.println(doc.containsKey("fact") ? "YES" : "NO");
                    
            Serial.print("Значення yes означає: ");
            Serial.println(doc["preset"]["time_type"]["yes"].as<const char*>());
                    
            Serial.print("Значення no означає: ");
            Serial.println(doc["preset"]["time_type"]["no"].as<const char*>());
            
            JsonObject group = doc["fact"]["data"]["1797120000"]["GPV2.2"];
            
            Serial.println("Графік групи GPV2.2:");
            
            for (int i = 1; i <= 24; i++) {
                String hour = String(i);
                const char* status = group[hour];
            
                Serial.print(hour);
                Serial.print(": ");
                Serial.println(status ? status : "немає даних");
            }

            Serial.println("JSON успішно отримано!");
            Serial.printf("Розмір: %d байтів\n", payload.length());
            Serial.println("Перші 200 символів:");

            Serial.println(payload.substring(0, 200));
        } else {
            Serial.println("Помилка завантаження!");
        }

        https.end();
    } else {
        Serial.println("Не вдалося створити HTTPS-з'єднання!");
    }
}

void setup() {
    Serial.begin(115200);

    display.Init();
    display.Clear();

    display.Cursor(0, 2);
    display.Display("POWER ALARM");

    display.Cursor(1, 2);
    display.Display("Starting...");

    Serial.println("\n==============================");
    Serial.println("       POWER ALARM   ");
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

    display.Clear();
    display.Cursor(0, 0);
    display.Display("WiFi ERROR");

    return;
    }

    Serial.println("\nWi-Fi підключено!");
    testDownloadSchedule();

    display.Clear();
    display.Cursor(0, 0);
    display.Display("WiFi CONNECTED");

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
    char timeText[9];

    snprintf(
    timeText,
    sizeof(timeText),
    "%02d:%02d:%02d",
    timeInfo.tm_hour,
    timeInfo.tm_min,
    timeInfo.tm_sec
    );

    display.Clear();

    display.Cursor(0, 0);
    display.Display("POWER ALARM");

    display.Cursor(1, 0);
    display.Display(timeText);


    int currentMinutes =
        timeInfo.tm_hour * 60 + timeInfo.tm_min;

    int outageMinutes =
        outageHour * 60 + outageMinute;

    int remainingMinutes = outageMinutes - currentMinutes;

    if (remainingMinutes < 0) {
    remainingMinutes = 0;
    }
    int warningTime = outageMinutes - warningMinutes;

    char outageText[15];

    snprintf(
    outageText,
    sizeof(outageText),
    "OFF IN: %02d MIN",
    remainingMinutes
    );

    display.Cursor(2, 0);
    display.Display(outageText);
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

    delay(1000);
}