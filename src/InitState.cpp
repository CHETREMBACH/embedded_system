#include "InitState.hpp"
#include "LoggerMacros.hpp"
#include <thread>
#include <chrono>

void InitState::on_enter() {
    LOG_FSM_INFO("InitState: Entering init state");
    
    // Ждем немного чтобы гарантировать что callback'и установлены
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    // Запрашиваем переход в RunningState
    if (event_callback_) {
        Event transition_event;
        transition_event.type = Event::EVENT_INIT_COMPLETE;
        transition_event.data = 0;
        event_callback_(transition_event);
        LOG_FSM_DEBUG("InitState: Requested transition to running");
    } else {
        LOG_FSM_ERROR("InitState: Event callback is null!");
    }
}

void InitState::on_exit() {
    LOG_FSM_INFO("InitState: Exiting init state");
}

void InitState::handle_event(const Event& event) {
    LOG_FSM_DEBUG("InitState: Received event type: " + std::to_string(event.type));
}