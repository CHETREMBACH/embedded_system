#include "Logger.hpp"
#include "LoggerConfig.hpp"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <sstream>
#include <fstream>

// Конвертеры
const char* module_to_string(ModuleId module) {
    switch (module) {
        case ModuleId::MAIN: return "MAIN";
        case ModuleId::FSM: return "FSM";
        case ModuleId::GPIO: return "GPIO";
        case ModuleId::TIMER: return "TIMER";
        case ModuleId::UART: return "UART";
        case ModuleId::SPI: return "SPI";
        case ModuleId::I2C: return "I2C";
        case ModuleId::EVENT: return "EVENT";
        case ModuleId::SYSTEM: return "SYSTEM";
        default: return "UNKNOWN";
    }
}

const char* level_to_string(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::CRITICAL: return "CRITICAL";
        default: return "UNKNOWN";
    }
}

const char* level_to_emoji(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG: return "🐛";
        case LogLevel::INFO: return "✅";
        case LogLevel::WARNING: return "⚠️";
        case LogLevel::ERROR: return "❌";
        case LogLevel::CRITICAL: return "💥";
        default: return "❓";
    }
}

// Logger implementation
Logger& Logger::instance() {
    static Logger instance;
    return instance;
}

Logger::Logger() {
    reset_stats();
}

Logger::~Logger() {
    if (file_enabled_) {
        std::ofstream file(log_filename_, std::ios::app);
        if (file.is_open()) {
            file << "=== Logger shutdown ===" << std::endl;
        }
    }
}

void Logger::log(ModuleId module, LogLevel level, const std::string& message) {
    // Обновляем статистику
    {
        std::lock_guard<std::mutex> lock(stats_mutex_);
        stats_.total_messages++;
        stats_.messages_by_level[static_cast<int>(level)]++;
        stats_.messages_by_module[static_cast<int>(module)]++;
    }
    
    // Форматируем и выводим сообщение
    std::string formatted = format_message(module, level, message);
    
    if (console_enabled_) {
        write_to_console(module, level, formatted);
    }
    
    if (file_enabled_) {
        write_to_file(module, level, formatted);
    }
    
    if (syslog_enabled_) {
        write_to_syslog(module, level, formatted);
    }
}

// Быстрые методы
void Logger::debug(ModuleId module, const std::string& message) {
    log(module, LogLevel::DEBUG, message);
}

void Logger::info(ModuleId module, const std::string& message) {
    log(module, LogLevel::INFO, message);
}

void Logger::warning(ModuleId module, const std::string& message) {
    log(module, LogLevel::WARNING, message);
}

void Logger::error(ModuleId module, const std::string& message) {
    log(module, LogLevel::ERROR, message);
}

void Logger::critical(ModuleId module, const std::string& message) {
    log(module, LogLevel::CRITICAL, message);
}

// Форматирование сообщения
std::string Logger::format_message(ModuleId module, LogLevel level, 
                                  const std::string& message) {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    char buffer[80];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&time));
    
    std::stringstream ss;
    ss << "[" << buffer << "." << std::setfill('0') << std::setw(3) << ms.count() << "] "
       << "[" << module_to_string(module) << "] "
       << "[" << level_to_emoji(level) << " " << level_to_string(level) << "] "
       << message;
    
    return ss.str();
}

// Методы вывода
void Logger::write_to_console(ModuleId module, LogLevel level, 
                             const std::string& message) {
    const char* color = "";
    const char* reset = "\033[0m";
    
    switch (level) {
        case LogLevel::DEBUG: color = "\033[36m"; break; // Cyan
        case LogLevel::INFO: color = "\033[32m"; break;  // Green
        case LogLevel::WARNING: color = "\033[33m"; break; // Yellow
        case LogLevel::ERROR: color = "\033[31m"; break; // Red
        case LogLevel::CRITICAL: color = "\033[35m"; break; // Magenta
        default: color = "\033[0m"; break;
    }
    
    std::cout << color << message << reset << std::endl;
}

void Logger::write_to_file(ModuleId module, LogLevel level,
                          const std::string& message) {
    std::lock_guard<std::mutex> lock(file_mutex_);
    std::ofstream file(log_filename_, std::ios::app);
    if (file.is_open()) {
        file << message << std::endl;
    }
}

void Logger::write_to_syslog(ModuleId module, LogLevel level,
                            const std::string& message) {
    // TODO: Implement syslog integration
}

// Управление выводом
void Logger::enable_console_output(bool enable) {
    console_enabled_ = enable;
}

void Logger::enable_file_output(const std::string& filename) {
    log_filename_ = filename;
    file_enabled_ = true;
    
    std::ofstream file(log_filename_, std::ios::trunc);
    if (file.is_open()) {
        file << "=== Log started ===" << std::endl;
    }
}

void Logger::enable_syslog_output(bool enable) {
    syslog_enabled_ = enable;
}

// Статистика
Logger::Stats Logger::get_stats() const {
    std::lock_guard<std::mutex> lock(stats_mutex_);
    return stats_;
}

void Logger::reset_stats() {
    std::lock_guard<std::mutex> lock(stats_mutex_);
    stats_ = Stats{};
    for (int i = 0; i < 5; ++i) stats_.messages_by_level[i] = 0;
    for (int i = 0; i < 9; ++i) stats_.messages_by_module[i] = 0;
}

// Проверки включения
bool Logger::is_module_enabled(ModuleId module) const {
    return LoggerConfig::instance().is_module_enabled(module);
}

LogLevel Logger::get_module_level(ModuleId module) const {
    return LoggerConfig::instance().get_module_level(module);
}