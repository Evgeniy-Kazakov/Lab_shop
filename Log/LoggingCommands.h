#pragma once
#include <string>
#include "../Command.h"

class SetLoggerCommand : public Command {
    std::string type_;
    std::string fileName_;
public:
    SetLoggerCommand(ShopFacade& facade, std::string type, std::string fileName);
    std::string execute() override;
};

class SetFormatCommand : public Command {
    std::string type_;
public:
    SetFormatCommand(ShopFacade& facade, std::string type);
    std::string execute() override;
};
