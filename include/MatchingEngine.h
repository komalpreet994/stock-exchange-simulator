#ifndef MATCHINGENGINE_H
#define MATCHINGENGINE_H

#include "OrderBook.h"
#include <vector>
#include <string>

/**
 * @file MatchingEngine.h
 * @brief Implements the order matching logic with price/time priority
 * 
 * MATCHING ALGORITHM:
 * 
 * When a new order arrives:
 * 1. If it's a BID, try to match with ASKs (starting from lowest ask price)
 * 2. If it's an ASK, try to match with BIDs (starting from highest bid price)
 * 3. Match orders at each price level in time priority (FIFO)
 * 4. Continue matching until:
 *    - Incoming order is fully filled, OR
 *    - No more matching orders exist, OR
 *    - Price levels no longer cross
 * 5. If incoming order has remaining quantity, add it to the book
 * 
 * PRICE/TIME PRIORITY:
 * - Price priority: Best prices get matched first
 * - Time priority: At same price level, earlier orders get matched first
 */

// Structure to represent a trade execution
struct Trade {
    unsigned long long buyOrderId;   // ID of buy order
    unsigned long long sellOrderId;  // ID of sell order
    double price;                     // Execution price
    unsigned int quantity;            // Executed quantity
    std::time_t timestamp;            // Execution time

    std::string toString() const;
};

/**
 * @class MatchingEngine
 * @brief Handles order matching and trade execution
 * 
 * The matching engine is responsible for:
 * - Matching incoming orders against the order book
 * - Executing trades when orders cross
 * - Maintaining price/time priority
 * - Recording trade history
 */
class MatchingEngine {
private:
    OrderBook& orderBook;              // Reference to the order book
    std::vector<Trade> tradeHistory;   // History of all executed trades

    /**
     * @brief Try to match a bid order against asks
     * @param order The incoming bid order
     * @return Remaining quantity after matching
     * 
     * Matches against asks starting from lowest price (best ask).
     * At each price level, matches in time priority (FIFO).
     */
    unsigned int matchBid(Order& order);

    /**
     * @brief Try to match an ask order against bids
     * @param order The incoming ask order
     * @return Remaining quantity after matching
     * 
     * Matches against bids starting from highest price (best bid).
     * At each price level, matches in time priority (FIFO).
     */
    unsigned int matchAsk(Order& order);

    /**
     * @brief Record a trade execution
     * @param buyOrderId ID of the buy order
     * @param sellOrderId ID of the sell order
     * @param price Execution price
     * @param quantity Executed quantity
     */
    void recordTrade(unsigned long long buyOrderId, unsigned long long sellOrderId, 
                     double price, unsigned int quantity);

public:
    /**
     * @brief Constructor
     * @param book Reference to the order book
     */
    explicit MatchingEngine(OrderBook& book);

    /**
     * @brief Process an incoming order
     * @param order The order to process
     * @return true if order was successfully processed
     * 
     * Process:
     * 1. Try to match order against opposite side
     * 2. If order has remaining quantity, add to book
     * 3. Display execution results
     */
    bool processOrder(Order order);

    /**
     * @brief Get trade history
     * @return Vector of all executed trades
     */
    const std::vector<Trade>& getTradeHistory() const { return tradeHistory; }

    /**
     * @brief Display recent trades
     * @param count Number of recent trades to display
     */
    void displayRecentTrades(int count = 10) const;

    /**
     * @brief Display all trades
     */
    void displayAllTrades() const;
};

#endif // MATCHINGENGINE_H
