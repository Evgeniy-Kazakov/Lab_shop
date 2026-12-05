#include <iostream>
#include <string>
#include <windows.h>
#include "ShopFacade.h"

void runCommand(ShopFacade& facade, const std::string& line) {
    std::cout << "> " << line << std::endl;
    try {
        if (!facade.processInput(line)) {
            std::cout << "Неизвестная команда. Введите help" << std::endl;
        }
    }
    catch (std::exception& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    ShopFacade facade;

    std::cout << "Сценарий 1" << std::endl;
    runCommand(facade, "set_logger console");
    runCommand(facade, "set_format text");
    runCommand(facade, "add product Smartphone \"iPhone 15\" 100000 5");
    runCommand(facade, "create order \"Иван\" 1:2 courier");

    std::cout << std::endl << "Сценарий 2" << std::endl;
    runCommand(facade, "set_logger file logs.json");
    runCommand(facade, "set_format json");
    runCommand(facade, "change price 1 90000");

    std::cout << std::endl << "Сценарий 3" << std::endl;
    runCommand(facade, "set_logger console");
    runCommand(facade, "set_format text");
    runCommand(facade, "ship order 1");
    runCommand(facade, "set_logger null");
    runCommand(facade, "cancel order 1");
    runCommand(facade, "set_logger console");
    runCommand(facade, "show statistics");

    std::cout << std::endl << "Сценарий 4" << std::endl;
    runCommand(facade, "set_format csv");
    runCommand(facade, "show products");
    runCommand(facade, "set_format text");
    runCommand(facade, "show products");

    std::cout << std::endl << "Введите команду (help - список команд, exit - выход)" << std::endl;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "exit") {
            break;
        }
        if (!line.empty()) {
            runCommand(facade, line);
        }
    }
    return 0;
}
