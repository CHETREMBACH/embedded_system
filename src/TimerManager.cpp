#include "TimerManager.hpp"
#include "LoggerMacros.hpp"
#include <chrono>
#include <thread>

TimerManager::TimerManager() : running_(false) {}

TimerManager::~TimerManager() {
    shutdown();
}

bool TimerManager::init() {
    running_.store(true);
    timer_thread_ = std::thread(&TimerManager::timer_worker, this);
    
    LOG_TIMER_INFO("TimerManager initialized");
    return true;
}

void TimerManager::shutdown() {
    if (!running_.load()) return;
    
    running_.store(false);
    if (timer_thread_.joinable()) {
        timer_thread_.join();
    }
    
    LOG_TIMER_INFO("TimerManager shutdown");
}

uint32_t TimerManager::create_timer(uint32_t interval_ms, bool periodic, 
                                  std::function<void()> callback) {
    std::lock_guard<std::mutex> lock(timers_mutex_);
    
    uint32_t timer_id = next_timer_id_++;
    
    TimerInfo timer;
    timer.id = timer_id;
    timer.interval_ms = interval_ms;
    timer.periodic = periodic;
    timer.callback = callback;
    timer.last_trigger = std::chrono::steady_clock::now();
    
    timers_[timer_id] = timer;
    
    LOG_TIMER_DEBUG("Created timer " + std::to_string(timer_id) + 
                   ", interval: " + std::to_string(interval_ms) + "ms");
    
    return timer_id;
}

bool TimerManager::remove_timer(uint32_t timer_id) {
    std::lock_guard<std::mutex> lock(timers_mutex_);
    
    auto it = timers_.find(timer_id);
    if (it != timers_.end()) {
        timers_.erase(it);
        LOG_TIMER_DEBUG("Removed timer: " + std::to_string(timer_id));
        return true;
    }
    
    return false;
}

void TimerManager::timer_worker() {
    LOG_TIMER_INFO("Timer worker thread started");
    
    while (running_.load()) {
        auto now = std::chrono::steady_clock::now();
        
        {
            std::lock_guard<std::mutex> lock(timers_mutex_);
            
            for (auto& [id, timer] : timers_) {
                auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                    now - timer.last_trigger).count();
                
                if (elapsed >= timer.interval_ms) {
                    try {
                        timer.callback();
                    } catch (const std::exception& e) {
                        LOG_TIMER_ERROR("Timer callback error: " + std::string(e.what()));
                    }
                    
                    timer.last_trigger = now;
                    
                    if (!timer.periodic) {
                        timers_to_remove_.push_back(id);
                    }
                }
            }
            
            // Удаляем одноразовые таймеры
            for (auto id : timers_to_remove_) {
                timers_.erase(id);
            }
            timers_to_remove_.clear();
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    
    LOG_TIMER_INFO("Timer worker thread stopped");
}

size_t TimerManager::get_active_timers_count() const {
    std::lock_guard<std::mutex> lock(timers_mutex_);
    return timers_.size();
}