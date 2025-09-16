#pragma once

#include <cstdint>
#include <ctime>

// Базовый класс события
struct Event {
    enum Type {
        EVENT_INIT_COMPLETE,
        EVENT_TIMER_TICK,
        EVENT_GPIO_CHANGE,
        EVENT_SHUTDOWN,
        EVENT_ERROR
    };
    
    Type type;
    uint32_t data;
    timespec timestamp;
};

// Команды для GPIO
struct GPIOCommand {
    enum Action {
        GPIO_SET_DIRECTION,
        GPIO_SET_VALUE,
        GPIO_SET_PULL
    };
    
    Action action;
    uint8_t pin;
    uint8_t value;
};