#pragma once
#include "../Handler.h"

class SetLoggerHandler : public Handler {
public:
    using Handler::Handler;
protected:
    bool process(const std::vector<std::string>& tokens) override;
};

class SetFormatHandler : public Handler {
public:
    using Handler::Handler;
protected:
    bool process(const std::vector<std::string>& tokens) override;
};
