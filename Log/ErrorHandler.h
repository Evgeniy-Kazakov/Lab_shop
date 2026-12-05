#pragma once
#include <memory>
#include <string>
#include "ILogger.h"

class ErrorHandler {
    std::shared_ptr<ILogger> logger_;
public:
    explicit ErrorHandler(std::shared_ptr<ILogger> logger);
    void reportError(const std::string& source, const std::string& message);
};
