#include "FSMOrchestrator.hpp"
#include "State.hpp"
#include "InitState.hpp"
#include "RunningState.hpp"
#include "LoggerMacros.hpp"
#include <thread>
#include <chrono>

FSMOrchestrator::FSMOrchestrator() 
    : running_(false), current_state_(nullptr) {}

FSMOrchestrator::~FSMOrchestrator() {
    shutdown();
}

bool FSMOrchestrator::init() {
    LOG_FSM_DEBUG("FSMOrchestrator initializing");
    
    // Устанавливаем callback'и ДО создания состояний
    // (пока это пустые callback'и, но они будут установлены SystemController позже)
    
    // Создаем и регистрируем состояния
    register_state("init", std::make_unique<InitState>());
    register_state("running", std::make_unique<RunningState>());
    
    // Переходим в начальное состояние
    if (!transition_to("init")) {
        LOG_FSM_ERROR("Failed to transition to init state");
        return false;
    }
    
    // Запускаем поток обработки FSM
    running_.store(true);
    fsm_worker_thread_ = std::thread(&FSMOrchestrator::fsm_worker, this);
    
    LOG_FSM_INFO("FSMOrchestrator initialized");
    return true;
}

void FSMOrchestrator::shutdown() {
    if (!running_.load()) return;
    
    running_.store(false);
    if (fsm_worker_thread_.joinable()) {
        fsm_worker_thread_.join();
    }
    
    if (current_state_) {
        current_state_->on_exit();
    }
    
    LOG_FSM_INFO("FSMOrchestrator shutdown");
}

void FSMOrchestrator::register_state(const std::string& name, std::unique_ptr<State> state) {
    // Устанавливаем callback'и при регистрации состояния
    state->set_gpio_callback([this](const GPIOCommand& cmd) {
        if (gpio_callback_) {
            gpio_callback_(cmd);
        } else {
            LOG_FSM_WARNING("GPIO callback not set yet");
        }
    });
    
    state->set_timer_callback([this](uint32_t id, uint32_t interval, bool periodic) {
        if (timer_callback_) {
            timer_callback_(id, interval, periodic);
        } else {
            LOG_FSM_WARNING("Timer callback not set yet");
        }
    });
    
    state->set_event_callback([this](const Event& event) {
        this->handle_event(event);
    });
    
    states_[name] = std::move(state);
}

bool FSMOrchestrator::transition_to(const std::string& state_name) {
    auto it = states_.find(state_name);
    if (it == states_.end()) {
        LOG_FSM_ERROR("State not found: " + state_name);
        return false;
    }
    
    if (current_state_) {
        current_state_->on_exit();
        LOG_FSM_DEBUG("Exited state: " + current_state_->get_name());
    }
    
    current_state_ = it->second.get();
    current_state_->on_enter();
    
    LOG_FSM_INFO("Transitioned to state: " + state_name);
    return true;
}

void FSMOrchestrator::handle_event(const Event& event) {
    if (!current_state_) {
        LOG_FSM_WARNING("No current state to handle event");
        return;
    }
    
    LOG_FSM_DEBUG("Handling event type: " + std::to_string(event.type) + 
                 " in state: " + current_state_->get_name());
    
    // Обрабатываем специальные события перехода
    if (event.type == Event::EVENT_INIT_COMPLETE) {
        if (current_state_->get_name() == "Init") {
            LOG_FSM_DEBUG("Processing INIT_COMPLETE event, transitioning to running");
            transition_to("running");
        } else {
            LOG_FSM_WARNING("Received INIT_COMPLETE in wrong state: " + current_state_->get_name());
        }
        return; // Важно: return после перехода!
    }
    
    // Обычная обработка событий
    current_state_->handle_event(event);
}

void FSMOrchestrator::fsm_worker() {
    LOG_FSM_INFO("FSM worker thread started");
    
    while (running_.load()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    
    LOG_FSM_INFO("FSM worker thread stopped");
}

void FSMOrchestrator::set_gpio_command_callback(std::function<void(const GPIOCommand&)> callback) {
    gpio_callback_ = callback;
    LOG_FSM_DEBUG("GPIO callback set");
}

void FSMOrchestrator::set_timer_command_callback(std::function<void(uint32_t, uint32_t, bool)> callback) {
    timer_callback_ = callback;
    LOG_FSM_DEBUG("Timer callback set");
}

std::string FSMOrchestrator::get_current_state_name() const {
    return current_state_ ? current_state_->get_name() : "None";
}