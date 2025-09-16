#pragma once

#include <string>
#include <atomic>
#include <unordered_map>
#include <memory>
#include <mutex>
#include <functional>

enum class LogLevel {
    DEBUG,      // 🐛 Детальная отладочная информация
    INFO,       // ✅ Информационные сообщения
    WARNING,    // ⚠️ Предупреждения
    ERROR,      // ❌ Ошибки
    CRITICAL    // 💥 Критические ошибки
};

enum class ModuleId {
    MAIN,       // Основной поток
    FSM,        // Конечный автомат
    GPIO,       // GPIO драйвер
    TIMER,      // Таймеры
    UART,       // UART драйвер
    SPI,        // SPI драйвер
    I2C,        // I2C драйвер
    EVENT,      // Система событий
    SYSTEM      // Системные сообщения
};

// Конвертеры
const char* module_to_string(ModuleId module);
const char* level_to_string(LogLevel level);
const char* level_to_emoji(LogLevel level);

class Logger {
public:
    static Logger& instance();
    
    // Основной метод логирования
    void log(ModuleId module, LogLevel level, const std::string& message);
    
    // Быстрые методы для каждого модуля
    void debug(ModuleId module, const std::string& message);
    void info(ModuleId module, const std::string& message);
    void warning(ModuleId module, const std::string& message);
    void error(ModuleId module, const std::string& message);
    void critical(ModuleId module, const std::string& message);
    
    // Проверки включения модулей
    bool is_module_enabled(ModuleId module) const;
    LogLevel get_module_level(ModuleId module) const;
    
    // Управление выводом
    void enable_console_output(bool enable);
    void enable_file_output(const std::string& filename);
    void enable_syslog_output(bool enable);
    
    // Статистика
    struct Stats {
        size_t total_messages;
        size_t messages_by_level[5];
        size_t messages_by_module[9];
    };
    
    Stats get_stats() const;
    void reset_stats();
    
    // Деструктор
    ~Logger();

private:
    Logger();
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    
    void write_to_console(ModuleId module, LogLevel level, 
                         const std::string& message);
    void write_to_file(ModuleId module, LogLevel level,
                      const std::string& message);
    void write_to_syslog(ModuleId module, LogLevel level,
                        const std::string& message);
    
    std::string format_message(ModuleId module, LogLevel level,
                              const std::string& message);
    
    std::atomic<bool> console_enabled_{true};
    std::atomic<bool> file_enabled_{false};
    std::atomic<bool> syslog_enabled_{false};
    std::string log_filename_;
    
    mutable std::mutex stats_mutex_;
    Stats stats_{};
    
    mutable std::mutex file_mutex_;
};