#include "FSMOrchestrator.hpp"
#include "State.hpp"
#include "InitState.hpp"
#include "RunningState.hpp"
#include "LoggerMacros.hpp"
#include <unistd.h>

FSMOrchestrator::FSMOrchestrator() 
    : running_(false), current_state_(nullptr) {}

FSMOrchestrator::~FSMOrchestrator() {
    shutdown();
}

bool FSMOrchestrator::init() {
    // Создаем и регистрируем состояния
    register_state("init", std::make_unique<InitState>());
    register_state("running", std::make_unique<RunningState>());
    
    // Устанавливаем callback'и для состояний
    for (auto& [name, state] : states_) {
        state->set_gpio_callback(gpio_callback_);
        state->set_timer_callback(timer_callback_);
    }
    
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
    state->set_gpio_callback(gpio_callback_);
    state->set_timer_callback(timer_callback_);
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
    if (current_state_) {
        // Обрабатываем специальные события перехода
        if (event.type == Event::EVENT_INIT_COMPLETE) {
            if (current_state_->get_name() == "Init") {
                LOG_FSM_DEBUG("Processing INIT_COMPLETE event");
                transition_to("running");
            }
            return;
        }
        
        // Обычная обработка событий
        current_state_->handle_event(event);
    }
}

void FSMOrchestrator::fsm_worker() {
    LOG_FSM_INFO("FSM worker thread started");
    
    while (running_.load()) {
        // В более сложной реализации здесь бы обрабатывалась очередь событий
        usleep(10000); // 10ms
    }
    
    LOG_FSM_INFO("FSM worker thread stopped");
}

void FSMOrchestrator::set_gpio_command_callback(std::function<void(const GPIOCommand&)> callback) {
    gpio_callback_ = callback;
}

void FSMOrchestrator::set_timer_command_callback(std::function<void(uint32_t, uint32_t, bool)> callback) {
    timer_callback_ = callback;
}

std::string FSMOrchestrator::get_current_state_name() const {
    return current_state_ ? current_state_->get_name() : "None";
}