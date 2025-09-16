#pragma once

#include <memory>
#include <unordered_map>
#include <atomic>
#include <thread>
#include <string>
#include <functional>
#include "EventTypes.hpp"

// Forward declarations
class State;

class FSMOrchestrator {
public:
    FSMOrchestrator();
    ~FSMOrchestrator();
    
    bool init();
    void shutdown();
    
    void register_state(const std::string& name, std::unique_ptr<State> state);
    bool transition_to(const std::string& state_name);
    void handle_event(const Event& event);
    
    void set_gpio_command_callback(std::function<void(const GPIOCommand&)> callback);
    void set_timer_command_callback(std::function<void(uint32_t, uint32_t, bool)> callback);
    
    // Утилиты
    bool is_running() const { return running_.load(); }
    std::string get_current_state_name() const;
    
private:
    void fsm_worker();
    
    std::atomic<bool> running_{false};
    std::thread fsm_worker_thread_;
    std::unordered_map<std::string, std::unique_ptr<State>> states_;
    State* current_state_{nullptr};
    
    std::function<void(const GPIOCommand&)> gpio_callback_;
    std::function<void(uint32_t, uint32_t, bool)> timer_callback_;
};