#include "GPIOInterface.hpp"
#include "LoggerMacros.hpp"
#include <gpiod.h>
#include <thread>
#include <chrono>
#include <string>

const uint8_t GPIOPins::led_pins[GPIOPins::LED_COUNT] = {
    GPIOPins::LED1,
    GPIOPins::LED2, 
    GPIOPins::LED3
};

GPIOInterface::GPIOInterface() : running_(false), chip_(nullptr) {}

GPIOInterface::~GPIOInterface() {
    shutdown();
}

bool GPIOInterface::init() {
    LOG_GPIO_INFO("GPIOInterface initializing with libgpiod");
    
    // Открываем GPIO chip
    chip_ = gpiod_chip_open_by_name("gpiochip0");
    if (!chip_) {
        LOG_GPIO_ERROR("Failed to open GPIO chip");
        return false;
    }
    
    // Настраиваем пины как выходы
    for (int i = 0; i < GPIOPins::LED_COUNT; ++i) {
        uint8_t pin = GPIOPins::led_pins[i];
        
        struct gpiod_line* line = gpiod_chip_get_line(chip_, pin);
        if (!line) {
            LOG_GPIO_ERROR("Failed to get GPIO line: " + std::to_string(pin));
            continue;
        }
        
        // Запрашиваем линию как выход
        if (gpiod_line_request_output(line, "embedded_system", 0) < 0) {
            LOG_GPIO_ERROR("Failed to set GPIO as output: " + std::to_string(pin));
            gpiod_line_release(line);
            continue;
        }
        
        // Выключаем светодиод изначально
        gpiod_line_set_value(line, 0);
        gpiod_line_release(line);
        
        LOG_GPIO_DEBUG("GPIO " + std::to_string(pin) + " configured as output");
    }
    
    running_.store(true);
    worker_thread_ = std::thread(&GPIOInterface::worker_function, this);
    
    LOG_GPIO_INFO("GPIOInterface initialized successfully");
    return true;
}

void GPIOInterface::shutdown() {
    if (!running_.load()) return;
    
    running_.store(false);
    if (worker_thread_.joinable()) {
        worker_thread_.join();
    }
    
    // Выключаем все светодиоды ДО закрытия chip
    if (chip_) {
        for (int i = 0; i < GPIOPins::LED_COUNT; ++i) {
            uint8_t pin = GPIOPins::led_pins[i];
            
            struct gpiod_line* line = gpiod_chip_get_line(chip_, pin);
            if (line) {
                // Сначала запрашиваем линию для записи
                if (gpiod_line_request_output(line, "embedded_system", 0) >= 0) {
                    gpiod_line_set_value(line, 0);  // Выключаем светодиод
                    gpiod_line_release(line);
                    LOG_GPIO_DEBUG("GPIO " + std::to_string(pin) + " turned off");
                }
            }
        }
        
        // Закрываем GPIO chip
        gpiod_chip_close(chip_);
        chip_ = nullptr;
    }
    
    LOG_GPIO_INFO("GPIOInterface shutdown");
}

bool GPIOInterface::set_direction(uint8_t pin, uint8_t direction) {
    if (!chip_) {
        LOG_GPIO_WARNING("GPIO chip not initialized");
        return false;
    }
    
    struct gpiod_line* line = gpiod_chip_get_line(chip_, pin);
    if (!line) {
        LOG_GPIO_ERROR("Failed to get GPIO line: " + std::to_string(pin));
        return false;
    }
    
    int ret;
    if (direction) {
        ret = gpiod_line_request_output(line, "embedded_system", 0);
    } else {
        ret = gpiod_line_request_input(line, "embedded_system");
    }
    
    gpiod_line_release(line);
    
    if (ret < 0) {
        LOG_GPIO_ERROR("Failed to set GPIO direction: " + std::to_string(pin));
        return false;
    }
    
    return true;
}

bool GPIOInterface::write_pin(uint8_t pin, uint8_t value) {
    if (!chip_) {
        LOG_GPIO_WARNING("Cannot write to GPIO " + std::to_string(pin) + " - chip not initialized");
        return false;
    }
    
    struct gpiod_line* line = gpiod_chip_get_line(chip_, pin);
    if (!line) {
        LOG_GPIO_ERROR("Failed to get GPIO line: " + std::to_string(pin));
        return false;
    }
    
    // Запрашиваем линию перед записью
    if (gpiod_line_request_output(line, "embedded_system", 0) < 0) {
        LOG_GPIO_ERROR("Failed to request GPIO line: " + std::to_string(pin));
        gpiod_line_release(line);
        return false;
    }
    
    // Записываем значение
    if (gpiod_line_set_value(line, value) < 0) {
        LOG_GPIO_ERROR("Failed to write GPIO value: " + std::to_string(pin));
        gpiod_line_release(line);
        return false;
    }
    
    gpiod_line_release(line);
    LOG_GPIO_DEBUG("GPIO " + std::to_string(pin) + " set to: " + std::to_string(value));
    
    return true;
}

uint8_t GPIOInterface::read_pin(uint8_t pin) {
    if (!chip_) {
        LOG_GPIO_WARNING("GPIO chip not initialized");
        return 0;
    }
    
    struct gpiod_line* line = gpiod_chip_get_line(chip_, pin);
    if (!line) {
        LOG_GPIO_ERROR("Failed to get GPIO line: " + std::to_string(pin));
        return 0;
    }
    
    // Запрашиваем линию как вход
    if (gpiod_line_request_input(line, "embedded_system") < 0) {
        LOG_GPIO_ERROR("Failed to request GPIO line as input: " + std::to_string(pin));
        gpiod_line_release(line);
        return 0;
    }
    
    int value = gpiod_line_get_value(line);
    gpiod_line_release(line);
    
    if (value < 0) {
        LOG_GPIO_ERROR("Failed to read GPIO value: " + std::to_string(pin));
        return 0;
    }
    
    return static_cast<uint8_t>(value);
}

void GPIOInterface::worker_function() {
    LOG_GPIO_INFO("GPIO worker thread started");
    
    while (running_.load()) {
        // Здесь можно добавить опрос кнопок или других входов
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    LOG_GPIO_INFO("GPIO worker thread stopped");
}

void GPIOInterface::set_event_callback(std::function<void(const Event&)> callback) {
    event_callback_ = callback;
}