#include "LoggerConfig.hpp"
#include <array>

LoggerConfig& LoggerConfig::instance() {
    static LoggerConfig instance;
    return instance;
}

LoggerConfig::LoggerConfig() {
    // По умолчанию все модули включены на INFO уровне
    for (int i = 0; i <= static_cast<int>(ModuleId::SYSTEM); ++i) {
        module_levels_[i] = LogLevel::INFO;
    }
}

void LoggerConfig::enable_module(ModuleId module, bool enable) {
    int bit = static_cast<int>(module);
    uint32_t mask = 1 << bit;
    
    if (enable) {
        enabled_modules_.fetch_or(mask, std::memory_order_relaxed);
    } else {
        enabled_modules_.fetch_and(~mask, std::memory_order_relaxed);
    }
}

bool LoggerConfig::is_module_enabled(ModuleId module) const {
    int bit = static_cast<int>(module);
    uint32_t mask = 1 << bit;
    return (enabled_modules_.load(std::memory_order_relaxed) & mask) != 0;
}

void LoggerConfig::set_module_level(ModuleId module, LogLevel level) {
    module_levels_[static_cast<int>(module)] = level;
}

LogLevel LoggerConfig::get_module_level(ModuleId module) const {
    return module_levels_[static_cast<int>(module)];
}

void LoggerConfig::set_global_level(LogLevel level) {
    global_level_.store(level, std::memory_order_relaxed);
}

LogLevel LoggerConfig::get_global_level() const {
    return global_level_.load(std::memory_order_relaxed);
}

void LoggerConfig::enable_all_modules(bool enable) {
    enabled_modules_.store(enable ? 0xFFFFFFFF : 0, std::memory_order_relaxed);
}