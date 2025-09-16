#pragma once

#include <functional>
#include <string>
#include "EventTypes.hpp"

class State {
public:
    virtual ~State() = default;
    virtual void on_enter() = 0;
    virtual void on_exit() = 0;
    virtual void handle_event(const Event& event) = 0;
    virtual std::string get_name() const = 0;
    
    // Callbacks (устанавливаются FSMOrchestrator)
    void set_gpio_callback(std::function<void(const GPIOCommand&)> callback) {
        gpio_callback_ = callback;
    }
    
    void set_timer_callback(std::function<void(uint32_t, uint32_t, bool)> callback) {
        timer_callback_ = callback;
    }
    
    void set_event_callback(std::function<void(const Event&)> callback) {
        event_callback_ = callback;
    }
    
protected:
    std::function<void(const GPIOCommand&)> gpio_callback_;
    std::function<void(uint32_t, uint32_t, bool)> timer_callback_;
    std::function<void(const Event&)> event_callback_;
};