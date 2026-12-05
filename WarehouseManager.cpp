#include "WarehouseManager.h"
#include "Operators.h"
#include <stdexcept>
#include <utility>
#include <sstream>

WarehouseManager::WarehouseManager(std::shared_ptr<ILogger> logger) : logger_(std::move(logger)) {
    if (!logger_) {
        throw std::invalid_argument("Логгер не задан");
    }
}

int WarehouseManager::getWarehouseNumber(const Warehouse* warehouse) const {
    for (std::size_t i = 0; i < warehouses_.size(); i++) {
        if (warehouses_[i].get() == warehouse) {
            return static_cast<int>(i) + 1;
        }
    }
    return 0;
}

int WarehouseManager::addWarehouse(std::size_t maxSize) {
    warehouses_.push_back(std::make_unique<Warehouse>(maxSize));
    return static_cast<int>(warehouses_.size());
}

Warehouse& WarehouseManager::getWarehouse(int warehouseId) {
    if (warehouseId < 1 || warehouseId > static_cast<int>(warehouses_.size())) {
        throw std::invalid_argument("Склад №" + std::to_string(warehouseId) + " не найден");
    }
    return *(warehouses_[warehouseId - 1]);
}

int WarehouseManager::addProduct(std::unique_ptr<Product> product) {
    if (!product) {
        throw std::invalid_argument("Товар не создан");
    }
    int productId = product->getId();
    Product* rawProduct = product.get();
    for (auto& warehouse : warehouses_) {
        if (warehouse->canAdd(productId)) {
            warehouse->addProduct(std::move(product));

            std::ostringstream text;
            text << "Склад №" << getWarehouseNumber(warehouse.get()) << ": принят товар " << *rawProduct
                 << ". Заполнение склада: " << *warehouse;
            logger_->log(LogEvent(LogLevel::Info, "WAREHOUSE", text.str()));

            return productId;
        }
    }
    throw std::runtime_error("Все склады заполнены");
}

Product* WarehouseManager::findProduct(int productId) {
    for (auto& warehouse : warehouses_) {
        Product* product = warehouse->findById(productId);
        if (product) {
            return product;
        }
    }
    return nullptr;
}

void WarehouseManager::removeProduct(int productId) {
    Product* product = findProduct(productId);
    if (!product) {
        throw std::invalid_argument("Товар №" + std::to_string(productId) + " не найден");
    }
    std::ostringstream text;
    text << "Склад №" << getWarehouseNumber(product->getWarehouse()) << ": удалён товар " << *product;
    product->getWarehouse()->removeById(productId);
    logger_->log(LogEvent(LogLevel::Info, "WAREHOUSE", text.str()));
}

void WarehouseManager::changePrice(int productId, int newPrice) {
    Product* product = findProduct(productId);
    if (!product) {
        throw std::invalid_argument("Товар №" + std::to_string(productId) + " не найден");
    }
    if (newPrice <= 0) {
        throw std::invalid_argument("Цена должна быть больше нуля");
    }
    int oldPrice = product->getPrice().getValue();
    product->setPrice(Price(newPrice));
    logger_->log(LogEvent(LogLevel::Info, "PRICE", "Изменение цены: " + product->getName() + " (№"
    + std::to_string(productId) + ") было:" + std::to_string(oldPrice) + " стало:" + std::to_string(newPrice)));
}

void WarehouseManager::changeQuantity(int productId, int delta) {
    Product* product = findProduct(productId);
    if (!product) {
        throw std::invalid_argument("Товар №" + std::to_string(productId) + " не найден");
    }
    int current = product->getQuantity().getValue();
    if (current + delta < 0) {
        throw std::invalid_argument("Остаток не может стать отрицательным (сейчас " + std::to_string(current) + ")");
    }
    product->changeQuantity(delta);

    int newQuantity = product->getQuantity().getValue();
    if (delta != 0) {
        std::string action = "принято ";
        if (delta < 0) {
            action = "списано ";
        }
        std::string text = "Склад №" + std::to_string(getWarehouseNumber(product->getWarehouse())) + ": " + action
            + std::to_string(delta < 0 ? -delta : delta) + " шт. товара " + product->getName()
            + " (№" + std::to_string(productId) + "), остаток " + std::to_string(newQuantity);
        logger_->log(LogEvent(LogLevel::Info, "WAREHOUSE", text));
    }
    if (newQuantity == 0 && delta < 0) {
        logger_->log(LogEvent(LogLevel::Warning, "WAREHOUSE", "Товар " + product->getName()
            + " (№" + std::to_string(productId) + ") закончился на складе"));
    }
}

void WarehouseManager::moveProduct(int productId, int newWarehouseId) {
    Product* product = findProduct(productId);
    if (!product) {
        throw std::invalid_argument("Товар №" + std::to_string(productId) + " не найден");
    }
    Warehouse& target = getWarehouse(newWarehouseId);
    if (product->getWarehouse() == &target) {
        throw std::logic_error("Товар уже находится на складе №" + std::to_string(newWarehouseId));
    }
    int oldWarehouseNumber = getWarehouseNumber(product->getWarehouse());
    if (!product->transferTo(target)) {
        throw std::runtime_error("Не удалось переместить товар: на складе №" + std::to_string(newWarehouseId) + " нет места");
    }
    std::ostringstream text;
    text << "Товар " << product->getName() << " (№" << productId << ") перемещён со склада №" << oldWarehouseNumber
         << " на склад №" << newWarehouseId << ". Заполнение склада №" << newWarehouseId << ": " << target;
    logger_->log(LogEvent(LogLevel::Info, "WAREHOUSE", text.str()));
}

std::string WarehouseManager::getProductsText() const {
    std::string text;
    for (std::size_t i = 0; i < warehouses_.size(); i++) {
        if (!text.empty()) {
            text += "\n";
        }
        text += "Склад №" + std::to_string(i + 1) + ":";
        bool isEmpty = true;
        for (Product* product : *(warehouses_[i])) {
            isEmpty = false;
            text += "\n  №" + std::to_string(product->getId()) + " " + product->getName()
                 + " | цена: " + std::to_string(product->getPrice().getValue())
                 + " | остаток: " + std::to_string(product->getQuantity().getValue());
        }
        if (isEmpty) {
            text += " пусто";
        }
    }
    return text;
}

std::string WarehouseManager::getLoadText() const {
    std::string text;
    for (std::size_t i = 0; i < warehouses_.size(); i++) {
        if (i > 0) {
            text += "\n";
        }
        std::size_t current = warehouses_[i]->getCurrentSize();
        std::size_t maxSize = warehouses_[i]->getMaxSize();
        text += "  Склад №" + std::to_string(i + 1) + ": " + std::to_string(current)
             + " из " + std::to_string(maxSize) + " позиций ( склад заполнен на " + std::to_string(current * 100 / maxSize) + "%)";
    }
    return text;
}
