#pragma once

#include <memory>
#include <atomic>
#include "EventTypes.hpp"

// Forward declarations
class FSMOrchestrator;
class TimerManager;
class GPIOInterface;

class SystemController {
public:
    SystemController();
    ~SystemController();
    
    bool initialize();
    void shutdown();
    void run();

    // Обработчики команд
    void handle_event(const Event& event);
    void handle_gpio_command(const GPIOCommand& cmd);
    void handle_timer_command(uint32_t timer_id, uint32_t interval_ms, bool periodic);
    
    // Утилиты
    bool is_running() const { return running_.load(); }
    
private:
    std::unique_ptr<FSMOrchestrator> fsm_orchestrator_;
    std::unique_ptr<TimerManager> timer_manager_;
    std::unique_ptr<GPIOInterface> gpio_interface_;
    std::atomic<bool> running_{false};
};