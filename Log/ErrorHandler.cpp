#include "ErrorHandler.h"
#include <stdexcept>
#include <utility>

ErrorHandler::ErrorHandler(std::shared_ptr<ILogger> logger) : logger_(std::move(logger)) {
    if (!logger_) {
        throw std::invalid_argument("Логгер не задан");
    }
}

void ErrorHandler::reportError(const std::string& source, const std::string& message) {
    logger_->log(LogEvent(LogLevel::Error, source, message));
}
