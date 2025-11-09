#include "OrderBook.h"
#include <iostream>
#include <iomanip>

/**
 * @brief Add order to the book
 * 
 * Process:
 * 1. Check if order ID already exists (prevent duplicates)
 * 2. Add order to appropriate price level (bid or ask)
 * 3. Store order location in hash map for fast lookup
 */
bool OrderBook::addOrder(const Order& order) {
    // Check for duplicate order ID
    if (orderMap.find(order.getOrderId()) != orderMap.end()) {
        return false;  // Order ID already exists
    }

    // Add to appropriate side based on order type
    if (order.getSide() == OrderSide::BID) {
        // Add to bid levels (sorted descending by price)
        auto& orderList = bidLevels[order.getPrice()];
        orderList.push_back(order);  // Add to end for time priority
        
        // Store location for O(1) lookup/deletion
        auto iter = orderList.end();
        --iter;  // Point to the newly added order
        orderMap[order.getOrderId()] = {order.getPrice(), iter, OrderSide::BID};
    } else {
        // Add to ask levels (sorted ascending by price)
        auto& orderList = askLevels[order.getPrice()];
        orderList.push_back(order);  // Add to end for time priority
        
        // Store location for O(1) lookup/deletion
        auto iter = orderList.end();
        --iter;  // Point to the newly added order
        orderMap[order.getOrderId()] = {order.getPrice(), iter, OrderSide::ASK};
    }

    return true;
}

/**
 * @brief Remove order from the book
 * 
 * Process:
 * 1. Lookup order location in O(1) using hash map
 * 2. Remove from price level list in O(1) using iterator
 * 3. Clean up empty price levels
 * 4. Remove from hash map
 */
bool OrderBook::removeOrder(unsigned long long orderId) {
    // O(1) lookup in hash map
    auto it = orderMap.find(orderId);
    if (it == orderMap.end()) {
        return false;  // Order not found
    }

    // Extract order location information
    const OrderLocation& loc = it->second;
    
    // Remove from appropriate price level
    if (loc.side == OrderSide::BID) {
        auto levelIt = bidLevels.find(loc.price);
        if (levelIt != bidLevels.end()) {
            levelIt->second.erase(loc.orderIter);  // O(1) deletion using iterator
            
            // Clean up empty price level
            if (levelIt->second.empty()) {
                bidLevels.erase(levelIt);
            }
        }
    } else {
        auto levelIt = askLevels.find(loc.price);
        if (levelIt != askLevels.end()) {
            levelIt->second.erase(loc.orderIter);  // O(1) deletion using iterator
            
            // Clean up empty price level
            if (levelIt->second.empty()) {
                askLevels.erase(levelIt);
            }
        }
    }

    // Remove from hash map
    orderMap.erase(it);
    return true;
}

/**
 * @brief Get best bid (highest price)
 * 
 * Since bidLevels is sorted in descending order, the first element is the best bid.
 * Time Complexity: O(1) - accessing first element of map
 */
const Order* OrderBook::getBestBid() const {
    if (bidLevels.empty()) {
        return nullptr;
    }
    
    const auto& orderList = bidLevels.begin()->second;
    if (orderList.empty()) {
        return nullptr;
    }
    
    return &(orderList.front());  // First order in list (time priority)
}

/**
 * @brief Get best ask (lowest price)
 * 
 * Since askLevels is sorted in ascending order, the first element is the best ask.
 * Time Complexity: O(1) - accessing first element of map
 */
const Order* OrderBook::getBestAsk() const {
    if (askLevels.empty()) {
        return nullptr;
    }
    
    const auto& orderList = askLevels.begin()->second;
    if (orderList.empty()) {
        return nullptr;
    }
    
    return &(orderList.front());  // First order in list (time priority)
}

/**
 * @brief Get all orders at a specific price level
 * 
 * Time Complexity: O(log n) for map lookup
 */
const std::list<Order>* OrderBook::getPriceLevel(double price, OrderSide side) const {
    if (side == OrderSide::BID) {
        auto it = bidLevels.find(price);
        if (it != bidLevels.end()) {
            return &(it->second);
        }
    } else {
        auto it = askLevels.find(price);
        if (it != askLevels.end()) {
            return &(it->second);
        }
    }
    return nullptr;
}

/**
 * @brief Check if order exists
 */
bool OrderBook::orderExists(unsigned long long orderId) const {
    return orderMap.find(orderId) != orderMap.end();
}

/**
 * @brief Get order by ID
 */
const Order* OrderBook::getOrder(unsigned long long orderId) const {
    auto it = orderMap.find(orderId);
    if (it == orderMap.end()) {
        return nullptr;
    }
    
    // Dereference the iterator stored in OrderLocation
    return &(*(it->second.orderIter));
}

/**
 * @brief Display the order book in a clean, readable format
 * 
 * Shows asks in ascending order (lowest first) and bids in descending order (highest first).
 * This mimics how real order books are displayed.
 */
void OrderBook::display(int maxLevels) const {
    std::cout << "\n" << std::string(80, '=') << "\n";
    std::cout << "                          ORDER BOOK\n";
    std::cout << std::string(80, '=') << "\n\n";

    // Display ASKs (in reverse to show lowest ask at bottom, closest to spread)
    std::cout << "ASKS (Sell Orders):\n";
    std::cout << std::string(80, '-') << "\n";
    
    if (askLevels.empty()) {
        std::cout << "  No ask orders\n";
    } else {
        int count = 0;
        // Reverse iterate to show highest ask first
        for (auto it = askLevels.rbegin(); it != askLevels.rend() && count < maxLevels; ++it, ++count) {
            std::cout << "  Price: " << std::fixed << std::setprecision(2) << std::setw(8) << it->first;
            
            // Calculate total quantity at this level
            unsigned int totalQty = 0;
            for (const auto& order : it->second) {
                totalQty += order.getQuantity();
            }
            std::cout << " | Total Qty: " << std::setw(6) << totalQty;
            std::cout << " | Orders: " << it->second.size() << "\n";
        }
    }

    // Display spread
    std::cout << "\n" << std::string(80, '-') << "\n";
    const Order* bestBid = getBestBid();
    const Order* bestAsk = getBestAsk();
    
    if (bestBid && bestAsk) {
        double spread = bestAsk->getPrice() - bestBid->getPrice();
        std::cout << "  SPREAD: " << std::fixed << std::setprecision(2) << spread;
        std::cout << " (Bid: " << bestBid->getPrice() << " | Ask: " << bestAsk->getPrice() << ")\n";
    } else {
        std::cout << "  SPREAD: N/A\n";
    }
    std::cout << std::string(80, '-') << "\n\n";

    // Display BIDs
    std::cout << "BIDS (Buy Orders):\n";
    std::cout << std::string(80, '-') << "\n";
    
    if (bidLevels.empty()) {
        std::cout << "  No bid orders\n";
    } else {
        int count = 0;
        for (const auto& level : bidLevels) {
            if (count >= maxLevels) break;
            
            std::cout << "  Price: " << std::fixed << std::setprecision(2) << std::setw(8) << level.first;
            
            // Calculate total quantity at this level
            unsigned int totalQty = 0;
            for (const auto& order : level.second) {
                totalQty += order.getQuantity();
            }
            std::cout << " | Total Qty: " << std::setw(6) << totalQty;
            std::cout << " | Orders: " << level.second.size() << "\n";
            count++;
        }
    }

    std::cout << "\n" << std::string(80, '=') << "\n";
    std::cout << "Total Orders: " << orderMap.size() << "\n";
    std::cout << std::string(80, '=') << "\n\n";
}
