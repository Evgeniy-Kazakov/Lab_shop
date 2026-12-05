#include "LoggingHandlers.h"
#include <stdexcept>
#include "LoggingCommands.h"
#include "../ShopFacade.h"

bool SetLoggerHandler::process(const std::vector<std::string>& tokens) {
    if (!matches(tokens, "set_logger")) {
        return false;
    }
    if (tokens.size() < 2 || tokens.size() > 3) {
        throw std::invalid_argument("Неверный формат команды. Правильно: set_logger <console|file|null> [<fileName>]");
    }
    std::string type = tokens[1];
    std::string fileName;
    if (tokens.size() == 3) {
        fileName = tokens[2];
    }
    facade_.executeCommand(std::make_unique<SetLoggerCommand>(facade_, type, fileName));
    return true;
}

bool SetFormatHandler::process(const std::vector<std::string>& tokens) {
    if (!matches(tokens, "set_format")) {
        return false;
    }
    checkArgumentsCount(tokens, 2, "set_format <text|json|csv>");
    facade_.executeCommand(std::make_unique<SetFormatCommand>(facade_, tokens[1]));
    return true;
}
