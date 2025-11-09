#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <ctime>

/**
 * @file Order.h
 * @brief Defines the Order class representing a single order in the exchange
 * 
 * An order contains all necessary information for trading:
 * - Unique identifier
 * - Side (BID/ASK)
 * - Price and quantity
 * - Timestamp for time priority
 */

// Enum to represent order side (BID = buy, ASK = sell)
enum class OrderSide {
    BID,  // Buy order
    ASK   // Sell order
};

/**
 * @class Order
 * @brief Represents a single order in the order book
 * 
 * Each order has a unique ID, side (BID/ASK), price, quantity, and timestamp.
 * The timestamp is used for time priority when orders have the same price.
 */
class Order {
private:
    unsigned long long orderId;      // Unique order identifier
    OrderSide side;                   // BID or ASK
    double price;                     // Price per unit
    unsigned int quantity;            // Number of units
    std::time_t timestamp;            // Time when order was created (for time priority)

public:
    /**
     * @brief Constructor for Order
     * @param id Unique order identifier
     * @param orderSide BID or ASK
     * @param orderPrice Price per unit
     * @param orderQty Quantity of units
     * 
     * Timestamp is automatically set to current time for time priority
     */
    Order(unsigned long long id, OrderSide orderSide, double orderPrice, unsigned int orderQty);

    // Getters
    unsigned long long getOrderId() const { return orderId; }
    OrderSide getSide() const { return side; }
    double getPrice() const { return price; }
    unsigned int getQuantity() const { return quantity; }
    std::time_t getTimestamp() const { return timestamp; }

    // Setter for quantity (used when partially filling orders)
    void setQuantity(unsigned int newQty) { quantity = newQty; }

    /**
     * @brief Convert order to string representation for display
     * @return String representation of the order
     */
    std::string toString() const;
};

#endif // ORDER_H
