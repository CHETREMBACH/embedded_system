#pragma once

#include <atomic>
#include <thread>
#include <functional>
#include <map>
#include <mutex>
#include <vector>
#include <chrono>

class TimerManager {
public:
    TimerManager();
    ~TimerManager();
    
    bool init();
    void shutdown();
    
    // Создание таймеров
    uint32_t create_timer(uint32_t interval_ms, bool periodic, 
                         std::function<void()> callback);
    bool remove_timer(uint32_t timer_id);
    
    // Утилиты
    bool is_running() const { return running_.load(); }
    size_t get_active_timers_count() const;
    
private:
    struct TimerInfo {
        uint32_t id;
        uint32_t interval_ms;
        bool periodic;
        std::function<void()> callback;
        std::chrono::steady_clock::time_point last_trigger;
    };
    
    void timer_worker();
    
    std::atomic<bool> running_{false};
    std::thread timer_thread_;
    std::map<uint32_t, TimerInfo> timers_;
    std::vector<uint32_t> timers_to_remove_;
    mutable std::mutex timers_mutex_;
    std::atomic<uint32_t> next_timer_id_{1};
};