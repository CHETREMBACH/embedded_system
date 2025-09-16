#include "SystemController.hpp"
#include "FSMOrchestrator.hpp"
#include "TimerManager.hpp"
#include "GPIOInterface.hpp"
#include "LoggerMacros.hpp"
#include <thread>
#include <chrono>

SystemController::SystemController() : running_(false) {
    fsm_orchestrator_ = std::make_unique<FSMOrchestrator>();
    timer_manager_ = std::make_unique<TimerManager>();
    gpio_interface_ = std::make_unique<GPIOInterface>();
}

SystemController::~SystemController() {
    shutdown();
}

bool SystemController::initialize() {
    LOG_MAIN_INFO("SystemController initializing");
    
    // Сначала устанавливаем callback'и в FSMOrchestrator
    fsm_orchestrator_->set_gpio_command_callback([this](const GPIOCommand& cmd) {
        LOG_FSM_DEBUG("Received GPIO command");
        this->handle_gpio_command(cmd);
    });
    
    fsm_orchestrator_->set_timer_command_callback([this](uint32_t timer_id, uint32_t interval_ms, bool periodic) {
        LOG_FSM_DEBUG("Received Timer command");
        this->handle_timer_command(timer_id, interval_ms, periodic);
    });
    
    // Теперь инициализируем компоненты
    if (!gpio_interface_->init()) {
        LOG_MAIN_ERROR("GPIO initialization failed");
        return false;
    }
    
    if (!timer_manager_->init()) {
        LOG_MAIN_ERROR("Timer manager initialization failed");
        return false;
    }
    
    if (!fsm_orchestrator_->init()) {
        LOG_MAIN_ERROR("FSM orchestrator initialization failed");
        return false;
    }
    
    running_.store(true);
    LOG_MAIN_INFO("SystemController initialized successfully");
    return true;
}

void SystemController::shutdown() {
    if (!running_.load()) return;
    
    running_.store(false);
    LOG_MAIN_INFO("SystemController shutting down");
    
    timer_manager_->shutdown();
    gpio_interface_->shutdown();
    fsm_orchestrator_->shutdown();
}

void SystemController::run() {
    // Главный цикл обработки событий
    while (running_.load()) {
        // Здесь будет обработка событий из event bus
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); // 100ms
    }
}

void SystemController::handle_gpio_command(const GPIOCommand& cmd) {
    if (!gpio_interface_) {
        LOG_MAIN_ERROR("GPIO interface not available");
        return;
    }
    
    switch (cmd.action) {
        case GPIOCommand::GPIO_SET_DIRECTION:
            gpio_interface_->set_direction(cmd.pin, cmd.value);
            break;
        case GPIOCommand::GPIO_SET_VALUE:
            gpio_interface_->write_pin(cmd.pin, cmd.value);
            break;
        default:
            LOG_MAIN_WARNING("Unknown GPIO command action: " + std::to_string(cmd.action));
            break;
    }
}

void SystemController::handle_timer_command(uint32_t timer_id, uint32_t interval_ms, bool periodic) {
    if (!timer_manager_) {
        LOG_MAIN_ERROR("Timer manager not available");
        return;
    }
    
    timer_manager_->create_timer(interval_ms, periodic, [timer_id, this]() {
        Event timer_event;
        timer_event.type = Event::EVENT_TIMER_TICK;
        timer_event.data = timer_id;
        clock_gettime(CLOCK_MONOTONIC, &timer_event.timestamp);
        
        this->handle_event(timer_event);
    });
}

void SystemController::handle_event(const Event& event) {
    if (fsm_orchestrator_) {
        fsm_orchestrator_->handle_event(event);
    } else {
        LOG_MAIN_WARNING("Cannot handle event - FSM orchestrator not available");
    }
}