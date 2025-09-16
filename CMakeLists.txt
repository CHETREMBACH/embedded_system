cmake_minimum_required(VERSION 3.12)
project(EmbeddedSystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Настройки компиляции
set(CMAKE_BUILD_TYPE Release)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Флаги компиляции
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror -O2 -pthread")

# Исходные файлы
file(GLOB_RECURSE SOURCES "src/*.cpp" "main.cpp")
file(GLOB_RECURSE HEADERS "include/*.hpp")

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Директории include
target_include_directories(${PROJECT_NAME} PRIVATE include)

# Библиотеки
find_library(PTHREAD_LIB pthread)
find_library(GPIOD_LIB gpiod)
target_link_libraries(${PROJECT_NAME} ${PTHREAD_LIB} ${GPIOD_LIB})

# Установка
install(TARGETS ${PROJECT_NAME} DESTINATION bin)
install(FILES ${HEADERS} DESTINATION include)