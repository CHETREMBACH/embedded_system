#pragma once

#include "Logger.hpp"
#include "LoggerConfig.hpp"

// Основные макросы логирования
#define LOG_DEBUG(module, message)    \
    do { \
        if (LoggerConfig::instance().is_module_enabled(module) && \
            LoggerConfig::instance().get_module_level(module) <= LogLevel::DEBUG) \
            Logger::instance().debug(module, message); \
    } while (0)

#define LOG_INFO(module, message)     \
    do { \
        if (LoggerConfig::instance().is_module_enabled(module) && \
            LoggerConfig::instance().get_module_level(module) <= LogLevel::INFO) \
            Logger::instance().info(module, message); \
    } while (0)

#define LOG_WARNING(module, message)  \
    do { \
        if (LoggerConfig::instance().is_module_enabled(module) && \
            LoggerConfig::instance().get_module_level(module) <= LogLevel::WARNING) \
            Logger::instance().warning(module, message); \
    } while (0)

#define LOG_ERROR(module, message)    \
    do { \
        if (LoggerConfig::instance().is_module_enabled(module) && \
            LoggerConfig::instance().get_module_level(module) <= LogLevel::ERROR) \
            Logger::instance().error(module, message); \
    } while (0)

#define LOG_CRITICAL(module, message) \
    do { \
        if (LoggerConfig::instance().is_module_enabled(module) && \
            LoggerConfig::instance().get_module_level(module) <= LogLevel::CRITICAL) \
            Logger::instance().critical(module, message); \
    } while (0)

// Специализированные макросы для модулей
#define LOG_MAIN_DEBUG(message)       LOG_DEBUG(ModuleId::MAIN, message)
#define LOG_MAIN_INFO(message)        LOG_INFO(ModuleId::MAIN, message)
#define LOG_MAIN_WARNING(message)     LOG_WARNING(ModuleId::MAIN, message)
#define LOG_MAIN_ERROR(message)       LOG_ERROR(ModuleId::MAIN, message)
#define LOG_MAIN_CRITICAL(message)    LOG_CRITICAL(ModuleId::MAIN, message)

#define LOG_FSM_DEBUG(message)        LOG_DEBUG(ModuleId::FSM, message)
#define LOG_FSM_INFO(message)         LOG_INFO(ModuleId::FSM, message)
#define LOG_FSM_WARNING(message)      LOG_WARNING(ModuleId::FSM, message)
#define LOG_FSM_ERROR(message)        LOG_ERROR(ModuleId::FSM, message)
#define LOG_FSM_CRITICAL(message)     LOG_CRITICAL(ModuleId::FSM, message)

#define LOG_GPIO_DEBUG(message)       LOG_DEBUG(ModuleId::GPIO, message)
#define LOG_GPIO_INFO(message)        LOG_INFO(ModuleId::GPIO, message)
#define LOG_GPIO_WARNING(message)     LOG_WARNING(ModuleId::GPIO, message)
#define LOG_GPIO_ERROR(message)       LOG_ERROR(ModuleId::GPIO, message)
#define LOG_GPIO_CRITICAL(message)    LOG_CRITICAL(ModuleId::GPIO, message)

#define LOG_TIMER_DEBUG(message)      LOG_DEBUG(ModuleId::TIMER, message)
#define LOG_TIMER_INFO(message)       LOG_INFO(ModuleId::TIMER, message)
#define LOG_TIMER_WARNING(message)    LOG_WARNING(ModuleId::TIMER, message)
#define LOG_TIMER_ERROR(message)      LOG_ERROR(ModuleId::TIMER, message)
#define LOG_TIMER_CRITICAL(message)   LOG_CRITICAL(ModuleId::TIMER, message)

#define LOG_SYSTEM_DEBUG(message)     LOG_DEBUG(ModuleId::SYSTEM, message)
#define LOG_SYSTEM_INFO(message)      LOG_INFO(ModuleId::SYSTEM, message)
#define LOG_SYSTEM_WARNING(message)   LOG_WARNING(ModuleId::SYSTEM, message)
#define LOG_SYSTEM_ERROR(message)     LOG_ERROR(ModuleId::SYSTEM, message)
#define LOG_SYSTEM_CRITICAL(message)  LOG_CRITICAL(ModuleId::SYSTEM, message)