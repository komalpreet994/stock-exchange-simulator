#include "MatchingEngine.h"
#include <iostream>
#include <iomanip>
#include <sstream>

/**
 * @brief Convert trade to string representation
 */
std::string Trade::toString() const {
    std::ostringstream oss;
    oss << "[Buy: " << buyOrderId << " | Sell: " << sellOrderId
        << " | Price: " << std::fixed << std::setprecision(2) << price
        << " | Qty: " << quantity << "]";
    return oss.str();
}

/**
 * @brief Constructor
 */
MatchingEngine::MatchingEngine(OrderBook& book) : orderBook(book) {}

/**
 * @brief Match a bid order against asks
 * 
 * Algorithm:
 * 1. Get best ask (lowest price)
 * 2. While bid price >= ask price and bid has quantity:
 *    a. Match with first order in ask level (time priority)
 *    b. Execute trade for min(bid qty, ask qty)
 *    c. Update or remove orders based on remaining quantity
 *    d. Move to next ask level if current level is exhausted
 * 3. Return remaining bid quantity
 */
unsigned int MatchingEngine::matchBid(Order& bid) {
    unsigned int remainingQty = bid.getQuantity();
    
    // Get reference to ask levels (sorted ascending - lowest price first)
    auto& askLevels = orderBook.getAskLevels();
    auto& orderMap = orderBook.getOrderMap();
    
    // Iterate through ask levels starting from lowest price
    auto levelIt = askLevels.begin();
    while (levelIt != askLevels.end() && remainingQty > 0) {
        double askPrice = levelIt->first;
        
        // Check if prices cross (bid price must be >= ask price to match)
        if (bid.getPrice() < askPrice) {
            break;  // No more matches possible
        }
        
        auto& orderList = levelIt->second;
        auto orderIt = orderList.begin();
        
        // Match with orders at this price level in time priority
        while (orderIt != orderList.end() && remainingQty > 0) {
            Order& ask = *orderIt;
            unsigned int askQty = ask.getQuantity();
            
            // Determine execution quantity (minimum of bid and ask quantities)
            unsigned int execQty = std::min(remainingQty, askQty);
            
            // Record the trade (execution price is the ask price - passive order price)
            recordTrade(bid.getOrderId(), ask.getOrderId(), askPrice, execQty);
            
            // Update quantities
            remainingQty -= execQty;
            askQty -= execQty;
            
            // Handle ask order based on remaining quantity
            if (askQty == 0) {
                // Ask order fully filled - remove it
                unsigned long long askId = ask.getOrderId();
                orderMap.erase(askId);  // Remove from order map
                orderIt = orderList.erase(orderIt);  // Remove from list and move to next
            } else {
                // Ask order partially filled - update quantity
                ask.setQuantity(askQty);
                ++orderIt;
            }
        }
        
        // If price level is empty, remove it and move to next
        if (orderList.empty()) {
            levelIt = askLevels.erase(levelIt);
        } else {
            ++levelIt;
        }
    }
    
    return remainingQty;
}

/**
 * @brief Match an ask order against bids
 * 
 * Algorithm:
 * 1. Get best bid (highest price)
 * 2. While ask price <= bid price and ask has quantity:
 *    a. Match with first order in bid level (time priority)
 *    b. Execute trade for min(ask qty, bid qty)
 *    c. Update or remove orders based on remaining quantity
 *    d. Move to next bid level if current level is exhausted
 * 3. Return remaining ask quantity
 */
unsigned int MatchingEngine::matchAsk(Order& ask) {
    unsigned int remainingQty = ask.getQuantity();
    
    // Get reference to bid levels (sorted descending - highest price first)
    auto& bidLevels = orderBook.getBidLevels();
    auto& orderMap = orderBook.getOrderMap();
    
    // Iterate through bid levels starting from highest price
    auto levelIt = bidLevels.begin();
    while (levelIt != bidLevels.end() && remainingQty > 0) {
        double bidPrice = levelIt->first;
        
        // Check if prices cross (ask price must be <= bid price to match)
        if (ask.getPrice() > bidPrice) {
            break;  // No more matches possible
        }
        
        auto& orderList = levelIt->second;
        auto orderIt = orderList.begin();
        
        // Match with orders at this price level in time priority
        while (orderIt != orderList.end() && remainingQty > 0) {
            Order& bid = *orderIt;
            unsigned int bidQty = bid.getQuantity();
            
            // Determine execution quantity (minimum of ask and bid quantities)
            unsigned int execQty = std::min(remainingQty, bidQty);
            
            // Record the trade (execution price is the bid price - passive order price)
            recordTrade(bid.getOrderId(), ask.getOrderId(), bidPrice, execQty);
            
            // Update quantities
            remainingQty -= execQty;
            bidQty -= execQty;
            
            // Handle bid order based on remaining quantity
            if (bidQty == 0) {
                // Bid order fully filled - remove it
                unsigned long long bidId = bid.getOrderId();
                orderMap.erase(bidId);  // Remove from order map
                orderIt = orderList.erase(orderIt);  // Remove from list and move to next
            } else {
                // Bid order partially filled - update quantity
                bid.setQuantity(bidQty);
                ++orderIt;
            }
        }
        
        // If price level is empty, remove it and move to next
        if (orderList.empty()) {
            levelIt = bidLevels.erase(levelIt);
        } else {
            ++levelIt;
        }
    }
    
    return remainingQty;
}

/**
 * @brief Record a trade execution
 */
void MatchingEngine::recordTrade(unsigned long long buyOrderId, unsigned long long sellOrderId,
                                  double price, unsigned int quantity) {
    Trade trade;
    trade.buyOrderId = buyOrderId;
    trade.sellOrderId = sellOrderId;
    trade.price = price;
    trade.quantity = quantity;
    trade.timestamp = std::time(nullptr);
    
    tradeHistory.push_back(trade);
    
    // Display execution message
    std::cout << "\n>>> TRADE EXECUTED <<<\n";
    std::cout << "  Buy Order ID:  " << buyOrderId << "\n";
    std::cout << "  Sell Order ID: " << sellOrderId << "\n";
    std::cout << "  Price:         " << std::fixed << std::setprecision(2) << price << "\n";
    std::cout << "  Quantity:      " << quantity << "\n";
    std::cout << std::string(50, '-') << "\n";
}

/**
 * @brief Process an incoming order
 * 
 * Main entry point for order processing.
 * Handles matching and adding to book.
 */
bool MatchingEngine::processOrder(Order order) {
    std::cout << "\n" << std::string(80, '=') << "\n";
    std::cout << "PROCESSING ORDER: " << order.toString() << "\n";
    std::cout << std::string(80, '=') << "\n";
    
    unsigned int originalQty = order.getQuantity();
    unsigned int remainingQty;
    
    // Try to match order against opposite side
    if (order.getSide() == OrderSide::BID) {
        remainingQty = matchBid(order);
    } else {
        remainingQty = matchAsk(order);
    }
    
    // Display matching results
    unsigned int filledQty = originalQty - remainingQty;
    if (filledQty > 0) {
        std::cout << "\n>>> ORDER PARTIALLY/FULLY MATCHED <<<\n";
        std::cout << "  Filled Quantity:    " << filledQty << "\n";
        std::cout << "  Remaining Quantity: " << remainingQty << "\n";
    } else {
        std::cout << "\n>>> NO MATCH FOUND <<<\n";
        std::cout << "  Order will be added to the book.\n";
    }
    
    // If order has remaining quantity, add it to the book
    if (remainingQty > 0) {
        order.setQuantity(remainingQty);
        if (orderBook.addOrder(order)) {
            std::cout << "\n>>> ORDER ADDED TO BOOK <<<\n";
            std::cout << "  Order ID: " << order.getOrderId() << "\n";
            std::cout << "  Quantity: " << remainingQty << "\n";
        } else {
            std::cout << "\n>>> ERROR: Failed to add order to book <<<\n";
            return false;
        }
    } else {
        std::cout << "\n>>> ORDER FULLY FILLED <<<\n";
    }
    
    std::cout << std::string(80, '=') << "\n";
    return true;
}

/**
 * @brief Display recent trades
 */
void MatchingEngine::displayRecentTrades(int count) const {
    std::cout << "\n" << std::string(80, '=') << "\n";
    std::cout << "                      RECENT TRADES\n";
    std::cout << std::string(80, '=') << "\n\n";
    
    if (tradeHistory.empty()) {
        std::cout << "No trades executed yet.\n";
    } else {
        int start = std::max(0, static_cast<int>(tradeHistory.size()) - count);
        for (int i = start; i < static_cast<int>(tradeHistory.size()); ++i) {
            std::cout << "Trade #" << (i + 1) << ": " << tradeHistory[i].toString() << "\n";
        }
    }
    
    std::cout << "\n" << std::string(80, '=') << "\n\n";
}

/**
 * @brief Display all trades
 */
void MatchingEngine::displayAllTrades() const {
    displayRecentTrades(tradeHistory.size());
}
