#include "LogFormatters.h"
#include <cstdio>
#include <sstream>
#include <stdexcept>
#include "../StringUtils.h"

static std::string timestampWithSpace(const std::string& timestamp) {
    std::string result = timestamp;
    for (char& symbol : result) {
        if (symbol == 'T') {
            symbol = ' ';
        }
    }
    return result;
}

static std::string escapeJson(const std::string& text) {
    std::string result;
    for (char symbol : text) {
        unsigned char code = static_cast<unsigned char>(symbol);
        if (symbol == '"') {
            result += "\\\"";
        }
        else if (symbol == '\\') {
            result += "\\\\";
        }
        else if (symbol == '\n') {
            result += "\\n";
        }
        else if (symbol == '\r') {
            result += "\\r";
        }
        else if (symbol == '\t') {
            result += "\\t";
        }
        else if (code < 0x20) {
            char buffer[8];
            std::snprintf(buffer, sizeof(buffer), "\\u%04x", code);
            result += buffer;
        }
        else {
            result += symbol;
        }
    }
    return result;
}

static std::string cleanForCsv(const std::string& text) {
    std::string result = text;
    for (char& symbol : result) {
        if (symbol == ';' || symbol == '\n' || symbol == '\r') {
            symbol = ' ';
        }
    }
    return result;
}

std::string TextFormatter::format(const LogEvent& event) const {
    std::ostringstream stream;
    stream << "[" << timestampWithSpace(event.timestamp) << "] "
           << "[" << logLevelToString(event.level) << "] "
           << "[" << event.source << "] "
           << event.message;
    return stream.str();
}

std::string JsonFormatter::format(const LogEvent& event) const {
    std::ostringstream stream;
    stream << "{\"timestamp\": \"" << event.timestamp << "\", "
           << "\"level\": \"" << logLevelToString(event.level) << "\", "
           << "\"source\": \"" << escapeJson(event.source) << "\", "
           << "\"message\": \"" << escapeJson(event.message) << "\"}";
    return stream.str();
}

std::string CsvFormatter::format(const LogEvent& event) const {
    std::ostringstream stream;
    stream << timestampWithSpace(event.timestamp) << ";"
           << logLevelToString(event.level) << ";"
           << cleanForCsv(event.source) << ";"
           << cleanForCsv(event.message);
    return stream.str();
}

std::unique_ptr<ILogFormatter> createFormatter(const std::string& type) {
    std::string lowerType = toLower(type);
    if (lowerType == "text") {
        return std::make_unique<TextFormatter>();
    }
    if (lowerType == "json") {
        return std::make_unique<JsonFormatter>();
    }
    if (lowerType == "csv") {
        return std::make_unique<CsvFormatter>();
    }
    throw std::invalid_argument("Неизвестный формат '" + type + "'. Доступные: text, json, csv");
}
