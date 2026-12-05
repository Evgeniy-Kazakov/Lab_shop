#include "LoggingProxy.h"
#include <stdexcept>
#include <utility>
#include "LogFormatters.h"
#include "Loggers.h"
#include "../StringUtils.h"

LoggingProxy::LoggingProxy()
    : currentLogger_(std::make_unique<NullLogger>()), loggerName_("null"), formatName_("text") {}

void LoggingProxy::log(const LogEvent& event) {
    currentLogger_->log(event);
}

void LoggingProxy::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    currentLogger_->setFormatter(std::move(formatter));
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    if (!logger) {
        throw std::invalid_argument("Логгер не задан");
    }
    currentLogger_ = std::move(logger);
}

void LoggingProxy::setLoggerFromString(const std::string& type, const std::string& fileName) {
    std::string lowerType = toLower(type);
    std::unique_ptr<ILogger> newLogger;
    if (lowerType == "console") {
        newLogger = std::make_unique<ConsoleLogger>();
    }
    else if (lowerType == "null") {
        newLogger = std::make_unique<NullLogger>();
    }
    else if (lowerType == "file") {
        if (fileName.empty()) {
            throw std::invalid_argument("Для file нужно указать имя файла: set_logger file <fileName>");
        }
        newLogger = std::make_unique<FileLogger>(fileName);
    }
    else {
        throw std::invalid_argument("Неизвестный логгер '" + type + "'. Доступные: console, file, null");
    }

    newLogger->setFormatter(createFormatter(formatName_));

    currentLogger_ = std::move(newLogger);
    loggerName_ = lowerType;
    if (lowerType == "file") {
        loggerName_ = "file " + fileName;
    }
}

void LoggingProxy::setFormatterFromString(const std::string& type) {
    std::unique_ptr<ILogFormatter> formatter = createFormatter(type);
    currentLogger_->setFormatter(std::move(formatter));
    formatName_ = toLower(type);
}

std::string LoggingProxy::getDescription() const {
    return "логгер: " + loggerName_ + ", формат: " + formatName_;
}
