#pragma once

#include "Logger.hpp"
#include <atomic>
#include <array>

class LoggerConfig {
public:
    static LoggerConfig& instance();
    
    // Включение/выключение модулей
    void enable_module(ModuleId module, bool enable);
    bool is_module_enabled(ModuleId module) const;
    
    // Установка уровня для модуля
    void set_module_level(ModuleId module, LogLevel level);
    LogLevel get_module_level(ModuleId module) const;
    
    // Глобальные настройки
    void set_global_level(LogLevel level);
    LogLevel get_global_level() const;
    
    void enable_all_modules(bool enable);
    
    // Деструктор
    ~LoggerConfig() = default;

private:
    LoggerConfig();
    LoggerConfig(const LoggerConfig&) = delete;
    LoggerConfig& operator=(const LoggerConfig&) = delete;
    
    std::atomic<LogLevel> global_level_{LogLevel::INFO};
    std::atomic<uint32_t> enabled_modules_{0xFFFFFFFF}; // Bitmask
    std::array<LogLevel, 9> module_levels_;
};