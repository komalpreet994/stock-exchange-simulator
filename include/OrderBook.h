#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "Order.h"
#include <map>
#include <list>
#include <unordered_map>
#include <memory>
#include <string>

/**
 * @file OrderBook.h
 * @brief Implements the order book with price/time priority
 * 
 * DATA STRUCTURE CHOICE EXPLANATION:
 * 
 * 1. std::map for price levels (bidLevels, askLevels):
 *    - Automatically maintains sorted order (descending for bids, ascending for asks)
 *    - O(log n) insertion/deletion, but we get O(1) access to best bid/ask
 *    - Key: price, Value: list of orders at that price
 * 
 * 2. std::list for orders at each price level:
 *    - Maintains time priority (FIFO)
 *    - O(1) insertion at back
 *    - O(1) deletion when we have iterator
 * 
 * 3. std::unordered_map for order lookup (orderMap):
 *    - O(1) average case lookup by order ID
 *    - Stores iterator to order in the list for O(1) deletion
 *    - Key: order ID, Value: {price, iterator to order in list, side}
 * 
 * This combination gives us:
 * - O(1) access to best bid/ask (top of map)
 * - O(1) order cancellation (lookup in hash map + list deletion)
 * - O(log n) order insertion (map insertion)
 * - O(1) access to price level (map lookup)
 */

// Structure to store order location for fast lookup and deletion
struct OrderLocation {
    double price;                           // Price level of the order
    std::list<Order>::iterator orderIter;   // Iterator to order in the list
    OrderSide side;                         // BID or ASK
};

/**
 * @class OrderBook
 * @brief Manages all orders with price/time priority
 * 
 * The order book maintains separate structures for bids and asks.
 * Bids are sorted in descending order (highest price first).
 * Asks are sorted in ascending order (lowest price first).
 */
class OrderBook {
private:
    // Price levels for bids (key: price, value: list of orders at that price)
    // Uses std::greater for descending order (highest bid first)
    std::map<double, std::list<Order>, std::greater<double>> bidLevels;
    
    // Price levels for asks (key: price, value: list of orders at that price)
    // Uses std::less (default) for ascending order (lowest ask first)
    std::map<double, std::list<Order>, std::less<double>> askLevels;
    
    // Fast lookup map: order ID -> order location
    // Enables O(1) order cancellation
    std::unordered_map<unsigned long long, OrderLocation> orderMap;

public:
    /**
     * @brief Add an order to the book
     * @param order The order to add
     * @return true if successful, false if order ID already exists
     * 
     * Time Complexity: O(log n) for map insertion + O(1) for list insertion
     */
    bool addOrder(const Order& order);

    /**
     * @brief Remove an order from the book
     * @param orderId The ID of the order to remove
     * @return true if successful, false if order not found
     * 
     * Time Complexity: O(1) average case
     * - O(1) hash map lookup
     * - O(1) list deletion using iterator
     * - O(1) hash map deletion
     */
    bool removeOrder(unsigned long long orderId);

    /**
     * @brief Get the best bid (highest price)
     * @return Pointer to best bid order, nullptr if no bids
     * 
     * Time Complexity: O(1)
     */
    const Order* getBestBid() const;

    /**
     * @brief Get the best ask (lowest price)
     * @return Pointer to best ask order, nullptr if no asks
     * 
     * Time Complexity: O(1)
     */
    const Order* getBestAsk() const;

    /**
     * @brief Get all orders at a specific price level
     * @param price The price level to query
     * @param side BID or ASK
     * @return Pointer to list of orders at that price, nullptr if level doesn't exist
     * 
     * Time Complexity: O(log n) for map lookup
     * Note: While map lookup is O(log n), we can access the price level itself in O(1)
     * if we already have an iterator to it (e.g., best bid/ask)
     */
    const std::list<Order>* getPriceLevel(double price, OrderSide side) const;

    /**
     * @brief Check if order exists
     * @param orderId The order ID to check
     * @return true if order exists
     * 
     * Time Complexity: O(1)
     */
    bool orderExists(unsigned long long orderId) const;

    /**
     * @brief Get order by ID
     * @param orderId The order ID to retrieve
     * @return Pointer to order, nullptr if not found
     * 
     * Time Complexity: O(1) lookup + O(1) dereference
     */
    const Order* getOrder(unsigned long long orderId) const;

    /**
     * @brief Display the entire order book
     * @param maxLevels Maximum number of price levels to display per side
     */
    void display(int maxLevels = 10) const;

    /**
     * @brief Get total number of orders
     */
    size_t getOrderCount() const { return orderMap.size(); }

    // Getters for matching engine to access price levels
    std::map<double, std::list<Order>, std::greater<double>>& getBidLevels() { return bidLevels; }
    std::map<double, std::list<Order>, std::less<double>>& getAskLevels() { return askLevels; }
    std::unordered_map<unsigned long long, OrderLocation>& getOrderMap() { return orderMap; }
};

#endif // ORDERBOOK_H
