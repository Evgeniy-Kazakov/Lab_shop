#pragma once
#include <string>

enum class LogLevel {
    Info, Warning, Error, Alert
};

inline std::string logLevelToString(LogLevel level) {
    switch (level) {
        case LogLevel::Info: return "INFO";
        case LogLevel::Warning: return "WARNING";
        case LogLevel::Error: return "ERROR";
        case LogLevel::Alert: return "ALERT";
    }
    return "UNKNOWN";
}

struct LogEvent {
    std::string timestamp;
    LogLevel level;
    std::string source;
    std::string message;

    LogEvent(LogLevel level, std::string source, std::string message);
    static std::string getCurrentTimestamp();
};
