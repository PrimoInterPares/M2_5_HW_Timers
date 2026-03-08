#pragma once
#include <cstdint>

struct Config {
    static constexpr uint8_t PIN_FAN_CONTROL = 4;
    static constexpr uint8_t CYCLE_PERIOD_SEC = 60;
    static constexpr uint8_t WORK_DURATION_SEC = 15;
    static constexpr uint8_t WDT_TIMEOUT_SEC = 30;
};