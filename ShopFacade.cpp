#include "ShopFacade.h"
#include <iostream>
#include <utility>
#include "OrderHandlers.h"
#include "ProductHandlers.h"
#include "ShowHandlers.h"
#include "Log/LoggingHandlers.h"


ShopFacade::ShopFacade() : logger_(std::make_shared<LoggingProxy>()), errorHandler_(logger_), warehouses_(logger_),
    orderManager_(3, logger_),mediator_(warehouses_, orderManager_, paymentSystem_, deliveryService_, logger_) {
    warehouses_.addWarehouse(10);
    warehouses_.addWarehouse(10);
    buildChain();
}

void ShopFacade::buildChain() {
    chain_ = std::make_unique<AddProductHandler>(*this);
    Handler* last = chain_.get();
    last = last->setNext(std::make_unique<ChangePriceHandler>(*this));
    last = last->setNext(std::make_unique<ChangeQuantityHandler>(*this));
    last = last->setNext(std::make_unique<MoveProductHandler>(*this));
    last = last->setNext(std::make_unique<RemoveProductHandler>(*this));
    last = last->setNext(std::make_unique<CreateOrderHandler>(*this));
    last = last->setNext(std::make_unique<CancelOrderHandler>(*this));
    last = last->setNext(std::make_unique<ConfirmPaymentHandler>(*this));
    last = last->setNext(std::make_unique<ShipOrderHandler>(*this));
    last = last->setNext(std::make_unique<ShowStatisticsHandler>(*this));
    last = last->setNext(std::make_unique<ShowProductsHandler>(*this));
    last = last->setNext(std::make_unique<ShowOrdersHandler>(*this));
    last = last->setNext(std::make_unique<ShowSettingsHandler>(*this));
    last = last->setNext(std::make_unique<SetLoggerHandler>(*this));
    last = last->setNext(std::make_unique<SetFormatHandler>(*this));
    last->setNext(std::make_unique<HelpHandler>(*this));
}

int ShopFacade::addProduct(const std::string& type, const std::string& name, int price, int quantity) {
    try {
        std::unique_ptr<Product> product = productFactory_.createProduct(type, name, price, quantity);
        int productId = warehouses_.addProduct(std::move(product));
        return productId;
    }
    catch (const std::exception& e) {
        errorHandler_.reportError("WAREHOUSE", e.what());
        throw;
    }
}

void ShopFacade::changePrice(int productId, int newPrice) {
    try {
        warehouses_.changePrice(productId, newPrice);
    }
    catch (const std::exception& e) {
        errorHandler_.reportError("PRICE", e.what());
        throw;
    }
}

void ShopFacade::changeQuantity(int productId, int delta) {
    try {
        warehouses_.changeQuantity(productId, delta);
    }
    catch (const std::exception& e) {
        errorHandler_.reportError("WAREHOUSE", e.what());
        throw;
    }
}

void ShopFacade::moveProduct(int productId, int newWarehouseId) {
    try {
        warehouses_.moveProduct(productId, newWarehouseId);
    }
    catch (const std::exception& e) {
        errorHandler_.reportError("WAREHOUSE", e.what());
        throw;
    }
}

void ShopFacade::removeProduct(int productId) {
    try {
        mediator_.onProductRemoved(productId);
        warehouses_.removeProduct(productId);
    }
    catch (const std::exception& e) {
        errorHandler_.reportError("WAREHOUSE", e.what());
        throw;
    }
}

std::shared_ptr<Order> ShopFacade::createOrder(const std::string& customer, const std::vector<OrderItemRequest>& items,
    const std::string& deliveryType, const std::shared_ptr<Discount>& promotion) {
    try {
        return mediator_.createOrder(customer, items, deliveryType, promotion);
    }
    catch (const std::exception& e) {
        errorHandler_.reportError("ORDER", e.what());
        throw;
    }
}

void ShopFacade::cancelOrder(int orderId) {
    try {
        mediator_.cancelOrder(orderId);
    }
    catch (const std::exception& e) {
        errorHandler_.reportError("ORDER", e.what());
        throw;
    }
}

void ShopFacade::confirmPayment(int orderId) {
    try {
        mediator_.confirmPayment(orderId);
    }
    catch (const std::exception& e) {
        errorHandler_.reportError("ORDER", e.what());
        throw;
    }
}

std::string ShopFacade::shipOrder(int orderId) {
    try {
        return mediator_.shipOrder(orderId);
    }
    catch (const std::exception& e) {
        errorHandler_.reportError("ORDER", e.what());
        throw;
    }
}

std::string ShopFacade::getStatistics() const {
    return mediator_.getStatistics();
}

std::string ShopFacade::listProducts() const {
    return warehouses_.getProductsText();
}

std::string ShopFacade::listOrders() const {
    return orderManager_.getActiveOrdersText();
}

std::string ShopFacade::getSettings() const {
    return "Складов: " + std::to_string(warehouses_.getWarehousesCount()) + "\n"
        + "Лимит активных заказов на одного клиента: " + std::to_string(orderManager_.getMaxOrders()) + "\n"
        + "Способы доставки: " + deliveryService_.getDeliveryTypesText() + "\n"
        + "Активные акции: " + mediator_.getPromotionsText();
}

void ShopFacade::executeCommand(std::unique_ptr<Command> command) {
    std::string result = command->execute();
    std::cout << result << std::endl;
    history_.push(std::move(command));
}

void ShopFacade::setLogger(const std::string& type, const std::string& fileName) {
    logger_->setLoggerFromString(type, fileName);
}

void ShopFacade::setFormat(const std::string& type) {
    logger_->setFormatterFromString(type);
}

std::string ShopFacade::getLoggingDescription() const {
    return logger_->getDescription();
}

bool ShopFacade::processInput(const std::string& input) {
    std::vector<std::string> tokens = splitTokens(input);
    if (!tokens.empty()) {
        std::string firstWord = toLower(tokens[0]);
        if (firstWord != "set_logger" && firstWord != "set_format") {
            logger_->log(LogEvent(LogLevel::Info, "USER", input));
        }
    }
    return chain_->handle(input);
}
