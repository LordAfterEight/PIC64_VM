#pragma once
#include <iostream>
#include <format>
#include <mutex>

/// @brief Logging verbosity levels.
enum LogLevel {
    /// @brief Trace-level logging.
    Trace,
    /// @brief Informational logging.
    Info,
    /// @brief Debug logging.
    Debug,
    /// @brief Error logging.
    Error,
}

/// @brief The active global logging level.
static GLOBAL_LOG_LEVEL = LogLevel::Trace;

/// @brief Writes a trace-level message when trace logging is enabled.
/// @param source The component that produced the message.
/// @param msg The message to write.
inline void trace(const std::string& source, const std::string& msg) {
    if (
        GLOBAL_LOG_LEVEL != LogLevel::Trace
    ) return;
    static std::mutex trace_mutex;
    const std::lock_guard<std::mutex> lock(trace_mutex);
    std::cout << "\x1b[38;2;200;100;255mTRACE\x1b[0m    " << std::format("{:<16}{}", "[" + source + "]", msg);
}
/// @brief Writes an informational message when info logging is enabled.
/// @param msg The message to write.
inline void info(const std::string& msg) {
    if (
        GLOBAL_LOG_LEVEL != LogLevel::Trace &&
        GLOBAL_LOG_LEVEL != LogLevel::Info
    ) return;
    std::cout << "\x1b[38;2;100;255;100mINFO\x1b[0m     " << msg;
}
/// @brief Writes a debug message when debug logging is enabled.
/// @param msg The message to write.
inline void debug(const std::string& msg) {
    if (
        GLOBAL_LOG_LEVEL != LogLevel::Trace &&
        GLOBAL_LOG_LEVEL != LogLevel::Info &&
        GLOBAL_LOG_LEVEL != LogLevel::Debug
    ) return;
    std::cout << "\x1b[38;2;255;255;0mDEBUG\x1b[0m    " << msg;
}
/// @brief Writes an error message when error logging is enabled.
/// @param msg The message to write.
inline void error(const std::string& msg) {
    if (
        GLOBAL_LOG_LEVEL != LogLevel::Trace &&
        GLOBAL_LOG_LEVEL != LogLevel::Info &&
        GLOBAL_LOG_LEVEL != LogLevel::Debug &&
        GLOBAL_LOG_LEVEL != LogLevel::Error
    ) return;
    std::cout << "\x1b[38;2;255;100;100mERROR\x1b[0m    " << msg;
}
