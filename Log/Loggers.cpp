#include "Loggers.h"
#include <iostream>
#include <stdexcept>
#include <utility>
#include "LogFormatters.h"

ConsoleLogger::ConsoleLogger() : formatter_(std::make_unique<TextFormatter>()) {}

void ConsoleLogger::log(const LogEvent& event) {
    std::cout << formatter_->format(event) << std::endl;
}

void ConsoleLogger::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    if (!formatter) {
        throw std::invalid_argument("Форматтер не задан");
    }
    formatter_ = std::move(formatter);
}

FileLogger::FileLogger(const std::string& fileName): fileName_(fileName), formatter_(std::make_unique<TextFormatter>()) {
    file_.open(fileName_, std::ios::app);
    if (!file_.is_open()) {
        throw std::runtime_error("Не удалось открыть файл лога '" + fileName_ + "'");
    }
}

FileLogger::~FileLogger() {
    if (file_.is_open()) {
        file_.close();
    }
}

void FileLogger::log(const LogEvent& event) {
    file_ << formatter_->format(event) << std::endl;
    if (!file_) {
        std::cerr << "Не удалось записать в файл лога '" << fileName_ << "'" << std::endl;
    }
}

void FileLogger::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    if (!formatter) {
        throw std::invalid_argument("Форматтер не задан");
    }
    formatter_ = std::move(formatter);
}

void NullLogger::log(const LogEvent&) {
}

void NullLogger::setFormatter(std::unique_ptr<ILogFormatter>) {
}
