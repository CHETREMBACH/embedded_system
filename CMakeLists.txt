cmake_minimum_required(VERSION 3.12)
project(EmbeddedSystem 
    VERSION 1.0.0
    DESCRIPTION "Embedded System with EDFSM architecture"
    LANGUAGES CXX
)

#-------------------------------------------------------------------------------
# Настройки компилятора и стандартов
#-------------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Включение свойств компилятора
include(CheckCXXCompilerFlag)
function(enable_cxx_compiler_flag_if_supported flag)
    check_cxx_compiler_flag("${flag}" HAVE_FLAG_${flag})
    if(HAVE_FLAG_${flag})
        add_compile_options(${flag})
    endif()
endfunction()

#-------------------------------------------------------------------------------
# Настройки сборки
#-------------------------------------------------------------------------------
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_VERBOSE_MAKEFILE OFF)

#-------------------------------------------------------------------------------
# Флаги компиляции
#-------------------------------------------------------------------------------
enable_cxx_compiler_flag_if_supported("-Wall")
enable_cxx_compiler_flag_if_supported("-Wextra")
enable_cxx_compiler_flag_if_supported("-Werror")
enable_cxx_compiler_flag_if_supported("-pedantic")
enable_cxx_compiler_flag_if_supported("-Wconversion")
enable_cxx_compiler_flag_if_supported("-Wshadow")
enable_cxx_compiler_flag_if_supported("-O2")
enable_cxx_compiler_flag_if_supported("-pthread")

# Флаги для отладки в Release mode
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    enable_cxx_compiler_flag_if_supported("-DNDEBUG")
    enable_cxx_compiler_flag_if_supported("-fno-exceptions")
    enable_cxx_compiler_flag_if_supported("-fno-rtti")
endif()

#-------------------------------------------------------------------------------
# Структура проекта
#-------------------------------------------------------------------------------
# Исходные файлы
set(SOURCES_DIR src)
set(INCLUDE_DIR include)

# Главный исполняемый файл
set(MAIN_SOURCE main.cpp)

# Core components
set(CORE_SOURCES
    ${SOURCES_DIR}/Logger.cpp
    ${SOURCES_DIR}/LoggerConfig.cpp
    ${SOURCES_DIR}/SystemController.cpp
    ${SOURCES_DIR}/FSMOrchestrator.cpp
    ${SOURCES_DIR}/TimerManager.cpp
    ${SOURCES_DIR}/GPIOInterface.cpp
)

# States
set(STATES_SOURCES
    ${SOURCES_DIR}/InitState.cpp
    ${SOURCES_DIR}/RunningState.cpp
)

# Header files
set(CORE_HEADERS
    ${INCLUDE_DIR}/Logger.hpp
    ${INCLUDE_DIR}/LoggerConfig.hpp
    ${INCLUDE_DIR}/LoggerMacros.hpp
    ${INCLUDE_DIR}/SystemController.hpp
    ${INCLUDE_DIR}/FSMOrchestrator.hpp
    ${INCLUDE_DIR}/TimerManager.hpp
    ${INCLUDE_DIR}/GPIOInterface.hpp
    ${INCLUDE_DIR}/EventTypes.hpp
    ${INCLUDE_DIR}/TimeTypes.hpp
)

set(STATES_HEADERS
    ${INCLUDE_DIR}/State.hpp
    ${INCLUDE_DIR}/InitState.hpp
    ${INCLUDE_DIR}/RunningState.hpp
)

# Все исходные файлы
set(ALL_SOURCES
    ${MAIN_SOURCE}
    ${CORE_SOURCES}
    ${STATES_SOURCES}
)

set(ALL_HEADERS
    ${CORE_HEADERS}
    ${STATES_HEADERS}
)

#-------------------------------------------------------------------------------
# Исполняемый файл
#-------------------------------------------------------------------------------
add_executable(${PROJECT_NAME}
    ${ALL_SOURCES}
    ${ALL_HEADERS}
)

#-------------------------------------------------------------------------------
# Настройки целевого файла
#-------------------------------------------------------------------------------
# Директории include
target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/${INCLUDE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/${SOURCES_DIR}
)

# Свойства целевого файла
set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
    OUTPUT_NAME "embedded-system"
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

#-------------------------------------------------------------------------------
# Зависимости и линковка
#-------------------------------------------------------------------------------
# Поиск необходимых библиотек
find_package(Threads REQUIRED)
find_library(GPIOD_LIB gpiod REQUIRED)

# Линковка
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Threads::Threads
        ${GPIOD_LIB}
)

#-------------------------------------------------------------------------------
# Установка
#-------------------------------------------------------------------------------
# Установка исполняемого файла
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
    COMPONENT runtime
)

# Установка заголовочных файлов
install(DIRECTORY ${INCLUDE_DIR}/
    DESTINATION include/${PROJECT_NAME}
    FILES_MATCHING PATTERN "*.hpp"
    COMPONENT development
)

#-------------------------------------------------------------------------------
# Дополнительные цели
#-------------------------------------------------------------------------------
# Цель для очистки
add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}
    COMMENT "Cleaning all build artifacts"
)

# Цель для форматирования кода (если есть clang-format)
find_program(CLANG_FORMAT clang-format)
if(CLANG_FORMAT)
    add_custom_target(format
        COMMAND ${CLANG_FORMAT} -i ${ALL_SOURCES} ${ALL_HEADERS}
        COMMENT "Formatting source code"
    )
endif()

#-------------------------------------------------------------------------------
# Информация о конфигурации
#-------------------------------------------------------------------------------
message(STATUS "================================================")
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Source files: ${MAIN_SOURCE} ${CORE_SOURCES} ${STATES_SOURCES}")
message(STATUS "Include directory: ${INCLUDE_DIR}")
message(STATUS "Output directory: ${CMAKE_BINARY_DIR}/bin")
message(STATUS "================================================")