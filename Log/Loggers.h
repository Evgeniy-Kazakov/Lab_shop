#pragma once
#include <fstream>
#include <memory>
#include <string>
#include "ILogger.h"

class ConsoleLogger : public ILogger {
    std::unique_ptr<ILogFormatter> formatter_;
public:
    ConsoleLogger();
    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;
};

class FileLogger : public ILogger {
    std::string fileName_;
    std::ofstream file_;
    std::unique_ptr<ILogFormatter> formatter_;
public:
    explicit FileLogger(const std::string& fileName);
    ~FileLogger() override;

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;
    const std::string& getFileName() const {return fileName_;}
};

class NullLogger : public ILogger {
public:
    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;
};
