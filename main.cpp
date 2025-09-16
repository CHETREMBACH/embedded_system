#include <iostream>
#include <csignal>
#include <unistd.h>
#include "SystemController.hpp"
#include "LoggerMacros.hpp"

volatile sig_atomic_t shutdown_requested = 0;

void signal_handler(int signal) {
    shutdown_requested = 1;
    LOG_MAIN_INFO("Received shutdown signal: " + std::to_string(signal));
}

int main() {
    // Настройка обработчиков сигналов
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    // Инициализация системы логирования
    LoggerConfig::instance().set_global_level(LogLevel::DEBUG);
    Logger::instance().enable_console_output(true);
    
    LOG_MAIN_INFO("Starting Embedded System...");
    
    try {
        SystemController system;
        
        if (!system.initialize()) {
            LOG_MAIN_CRITICAL("System initialization failed!");
            return 1;
        }
        
        LOG_MAIN_INFO("System started successfully. Press Ctrl+C to shutdown.");
        
        // Главный цикл ожидания
        while (!shutdown_requested) {
            usleep(100000); // 100ms
        }
        
    } catch (const std::exception& e) {
        LOG_MAIN_CRITICAL("Exception in main: " + std::string(e.what()));
        return 1;
    }
    
    LOG_MAIN_INFO("System shutdown complete.");
    return 0;
}