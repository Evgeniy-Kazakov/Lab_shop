#pragma once
#include <memory>
#include <string>
#include "ILogger.h"

class LoggingProxy : public ILogger {
    std::unique_ptr<ILogger> currentLogger_;
    std::string loggerName_;
    std::string formatName_;
public:
    LoggingProxy();

    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;

    void setLogger(std::unique_ptr<ILogger> logger);
    void setLoggerFromString(const std::string& type, const std::string& fileName = "");
    void setFormatterFromString(const std::string& type);

    std::string getDescription() const;
};
