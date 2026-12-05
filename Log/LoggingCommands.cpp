#include "LoggingCommands.h"
#include <utility>
#include "../ShopFacade.h"

SetLoggerCommand::SetLoggerCommand(ShopFacade& facade, std::string type, std::string fileName)
    : Command(facade), type_(std::move(type)), fileName_(std::move(fileName)) {}

std::string SetLoggerCommand::execute() {
    facade_.setLogger(type_, fileName_);
    return "Логирование переключено: " + facade_.getLoggingDescription();
}

SetFormatCommand::SetFormatCommand(ShopFacade& facade, std::string type)
    : Command(facade), type_(std::move(type)) {}

std::string SetFormatCommand::execute() {
    facade_.setFormat(type_);
    return "Формат логов изменён: " + facade_.getLoggingDescription();
}
