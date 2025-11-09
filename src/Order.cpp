#include "Order.h"
#include <sstream>
#include <iomanip>

/**
 * @brief Constructor implementation
 * 
 * Initializes order with provided parameters and sets timestamp to current time.
 * The timestamp is crucial for maintaining time priority in the order book.
 */
Order::Order(unsigned long long id, OrderSide orderSide, double orderPrice, unsigned int orderQty)
    : orderId(id), side(orderSide), price(orderPrice), quantity(orderQty) {
    timestamp = std::time(nullptr);  // Set to current time for time priority
}

/**
 * @brief Convert order to formatted string
 * 
 * Creates a readable representation of the order showing all key information.
 * Format: [ID: xxx | SIDE | Price: xxx | Qty: xxx]
 */
std::string Order::toString() const {
    std::ostringstream oss;
    oss << "[ID: " << orderId 
        << " | " << (side == OrderSide::BID ? "BID" : "ASK")
        << " | Price: " << std::fixed << std::setprecision(2) << price
        << " | Qty: " << quantity << "]";
    return oss.str();
}
