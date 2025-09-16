#pragma once

#include <atomic>
#include <thread>
#include <functional>
#include <vector>
#include "EventTypes.hpp"
#include <gpiod.h>

struct GPIOPins {
    static constexpr uint8_t LED1 = 2;   // BCM GPIO2
    static constexpr uint8_t LED2 = 3;   // BCM GPIO3  
    static constexpr uint8_t LED3 = 12;  // BCM GPIO12
    static constexpr uint8_t LED_COUNT = 3;
    
    static const uint8_t led_pins[LED_COUNT];
};

class GPIOInterface {
public:
    GPIOInterface();
    ~GPIOInterface();
    
    bool init();
    void shutdown();
    
    bool set_direction(uint8_t pin, uint8_t direction);
    bool write_pin(uint8_t pin, uint8_t value);
    uint8_t read_pin(uint8_t pin);
    
    void set_event_callback(std::function<void(const Event&)> callback);
    
    // Утилиты
    bool is_running() const { return running_.load(); }
    
private:
    void worker_function();
    
    std::atomic<bool> running_{false};
    std::thread worker_thread_;
    std::function<void(const Event&)> event_callback_;
    gpiod_chip* chip_{nullptr};
};