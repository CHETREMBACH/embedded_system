#pragma once

#include <chrono>
#include <ctime>

using Nanoseconds = std::chrono::nanoseconds;
using Microseconds = std::chrono::microseconds;
using Milliseconds = std::chrono::milliseconds;
using Seconds = std::chrono::seconds;

struct TimeSpec {
    time_t tv_sec;
    long tv_nsec;
};

// Утилиты для работы с временем
TimeSpec nanoseconds_to_timespec(uint64_t ns);
uint64_t timespec_to_nanoseconds(const TimeSpec& ts);
uint64_t get_current_nanoseconds();