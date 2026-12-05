#include "LogEvent.h"
#include <ctime>
#include <iomanip>
#include <sstream>
#include <utility>

LogEvent::LogEvent(LogLevel level, std::string source, std::string message)
    : timestamp(getCurrentTimestamp()), level(level), source(std::move(source)), message(std::move(message)) {}

std::string LogEvent::getCurrentTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm localTime{};
    localtime_s(&localTime, &now);
    std::ostringstream stream;
    stream << std::put_time(&localTime, "%Y-%m-%dT%H:%M:%S");
    return stream.str();
}
