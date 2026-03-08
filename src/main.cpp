#include <Arduino.h>
#include <Config.h>
#include <Ticker.h>
#include <esp_task_wdt.h>

Ticker cycleTimer; 
Ticker workTimer;  

volatile bool isFanRunning = false;

void turnFanOff() {
    digitalWrite(Config::PIN_FAN_CONTROL, LOW);
    isFanRunning = false;
    Serial.println("[TIMER] Вентилятор ВИМКНЕНО. Очікування наступного циклу...");
}

void turnFanOn() {
    
    if (isFanRunning) {
        Serial.println("[WARNING] Спроба повторного запуску! Вентилятор вже працює.");
        return; 
    }

    isFanRunning = true;
    digitalWrite(Config::PIN_FAN_CONTROL, HIGH);
    Serial.println("[TIMER] Вентилятор УВІМКНЕНО! Початок роботи.");

    workTimer.once(Config::WORK_DURATION_SEC, turnFanOff);
}

void setup() {
    Serial.begin(115200);
    
    pinMode(Config::PIN_FAN_CONTROL, OUTPUT);
    digitalWrite(Config::PIN_FAN_CONTROL, LOW);

    Serial.println("\n=== Система вентиляції запущена ===");

    Serial.println("Налаштування Watchdog...");
    esp_task_wdt_init(Config::WDT_TIMEOUT_SEC, true); 
    esp_task_wdt_add(NULL); 

    turnFanOn();

    cycleTimer.attach(Config::CYCLE_PERIOD_SEC, turnFanOn);
}

void loop() {
    esp_task_wdt_reset(); 
}