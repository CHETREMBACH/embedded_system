#include "RunningState.hpp"
#include "LoggerMacros.hpp"
#include "GPIOInterface.hpp"
#include <thread>
#include <chrono>

void RunningState::on_enter() {
    LOG_FSM_INFO("RunningState: Entering running state");
    
    current_led_ = 0;
    
    // Включаем первый светодиод
    if (gpio_callback_) {
        GPIOCommand cmd;
        cmd.action = GPIOCommand::GPIO_SET_VALUE;
        cmd.pin = GPIOPins::LED1;
        cmd.value = 1;
        gpio_callback_(cmd);
        LOG_GPIO_DEBUG("Sent GPIO command for LED1");
    } else {
        LOG_GPIO_ERROR("Cannot control LED - GPIO callback is null!");
    }
    
    // Запускаем таймер
    if (timer_callback_) {
        timer_callback_(1, 1000, true);
        LOG_TIMER_DEBUG("Sent Timer command");
    } else {
        LOG_TIMER_ERROR("Cannot start timer - Timer callback is null!");
    }
}

void RunningState::on_exit() {
    LOG_FSM_INFO("RunningState: Exiting running state");
    
    // Выключаем все светодиоды при выходе
    if (gpio_callback_) {
        for (int i = 0; i < GPIOPins::LED_COUNT; ++i) {
            GPIOCommand cmd;
            cmd.action = GPIOCommand::GPIO_SET_VALUE;
            cmd.pin = GPIOPins::led_pins[i];
            cmd.value = 0;
            gpio_callback_(cmd);
        }
    }
}

void RunningState::handle_event(const Event& event) {
    switch (event.type) {
        case Event::EVENT_TIMER_TICK:
            if (event.data == 1) { // Наш таймер
                move_to_next_led();
            }
            break;
        default:
            LOG_FSM_DEBUG("RunningState: Received event type: " + std::to_string(event.type));
            break;
    }
}

void RunningState::move_to_next_led() {
    // Выключаем текущий светодиод
    if (gpio_callback_) {
        GPIOCommand cmd;
        cmd.action = GPIOCommand::GPIO_SET_VALUE;
        cmd.pin = GPIOPins::led_pins[current_led_];
        cmd.value = 0;
        gpio_callback_(cmd);
    }
    
    // Переходим к следующему светодиоду
    current_led_ = (current_led_ + 1) % GPIOPins::LED_COUNT;
    
    // Включаем следующий светодиод
    if (gpio_callback_) {
        GPIOCommand cmd;
        cmd.action = GPIOCommand::GPIO_SET_VALUE;
        cmd.pin = GPIOPins::led_pins[current_led_];
        cmd.value = 1;
        gpio_callback_(cmd);
    }
    
    LOG_GPIO_DEBUG("RunningState: Moved to LED " + std::to_string(current_led_ + 1));
}