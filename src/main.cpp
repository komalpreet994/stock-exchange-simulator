#include "Order.h"
#include "OrderBook.h"
#include "MatchingEngine.h"
#include "Parser.h"
#include <iostream>
#include <string>
#include <limits>

/**
 * @file main.cpp
 * @brief Main entry point for the Stock Exchange Simulator
 * 
 * This program simulates a stock exchange with:
 * - Price/time priority order book
 * - Real-time order matching
 * - Trade execution and reporting
 * - Interactive command-line interface
 * 
 * ARCHITECTURE:
 * - Order: Represents a single buy/sell order
 * - OrderBook: Maintains all orders with O(1) price level access
 * - MatchingEngine: Handles order matching and trade execution
 * - Parser: Parses and validates user commands
 * - main: Orchestrates the program flow
 */

// Global order ID counter
// In a real system, this would be managed by a central ID generator
unsigned long long nextOrderId = 1;

/**
 * @brief Handle ADD command
 * @param engine Reference to matching engine
 * @param args Command arguments [side, price, quantity]
 */
void handleAddCommand(MatchingEngine& engine, const std::vector<std::string>& args) {
    try {
        // Parse arguments
        OrderSide side = (args[0] == "BID") ? OrderSide::BID : OrderSide::ASK;
        double price = std::stod(args[1]);
        unsigned int quantity = static_cast<unsigned int>(std::stoul(args[2]));
        
        // Create order with auto-generated ID
        Order order(nextOrderId++, side, price, quantity);
        
        // Process order through matching engine
        if (!engine.processOrder(order)) {
            std::cerr << "\n>>> ERROR: Failed to process order <<<\n";
        }
        
    } catch (const std::exception& e) {
        std::cerr << "\n>>> ERROR: Exception while processing order: " << e.what() << " <<<\n";
    }
}

/**
 * @brief Handle REMOVE command
 * @param book Reference to order book
 * @param args Command arguments [order_id]
 */
void handleRemoveCommand(OrderBook& book, const std::vector<std::string>& args) {
    try {
        unsigned long long orderId = std::stoull(args[0]);
        
        std::cout << "\n" << std::string(80, '=') << "\n";
        std::cout << "REMOVING ORDER: " << orderId << "\n";
        std::cout << std::string(80, '=') << "\n";
        
        // Check if order exists
        if (!book.orderExists(orderId)) {
            std::cout << "\n>>> ERROR: Order ID " << orderId << " not found <<<\n";
            std::cout << std::string(80, '=') << "\n";
            return;
        }
        
        // Get order details before removal
        const Order* order = book.getOrder(orderId);
        if (order) {
            std::cout << "\nOrder Details: " << order->toString() << "\n";
        }
        
        // Remove order
        if (book.removeOrder(orderId)) {
            std::cout << "\n>>> ORDER SUCCESSFULLY REMOVED <<<\n";
        } else {
            std::cout << "\n>>> ERROR: Failed to remove order <<<\n";
        }
        
        std::cout << std::string(80, '=') << "\n";
        
    } catch (const std::exception& e) {
        std::cerr << "\n>>> ERROR: Exception while removing order: " << e.what() << " <<<\n";
    }
}

/**
 * @brief Handle SHOW command
 * @param book Reference to order book
 */
void handleShowCommand(const OrderBook& book) {
    book.display();
}

/**
 * @brief Handle TRADES command
 * @param engine Reference to matching engine
 * @param args Command arguments [count]
 */
void handleTradesCommand(const MatchingEngine& engine, const std::vector<std::string>& args) {
    try {
        int count = std::stoi(args[0]);
        engine.displayRecentTrades(count);
    } catch (const std::exception& e) {
        std::cerr << "\n>>> ERROR: Exception while displaying trades: " << e.what() << " <<<\n";
    }
}

/**
 * @brief Main program loop
 * 
 * Handles user interaction and command processing.
 * Implements error handling for invalid commands and exceptions.
 */
int main() {
    // Initialize components
    OrderBook orderBook;
    MatchingEngine matchingEngine(orderBook);
    
    // Display welcome message
    Parser::displayWelcome();
    
    // Main command loop
    std::string input;
    bool running = true;
    
    while (running) {
        // Display prompt
        std::cout << "exchange> ";
        
        // Read command
        if (!std::getline(std::cin, input)) {
            // Handle EOF (Ctrl+D)
            std::cout << "\n";
            break;
        }
        
        // Skip empty lines
        if (input.empty()) {
            continue;
        }
        
        // Parse command
        Command cmd = Parser::parse(input);
        
        // Handle command
        if (cmd.type == CommandType::INVALID) {
            std::cerr << "\n>>> ERROR: " << cmd.errorMsg << " <<<\n\n";
            continue;
        }
        
        try {
            switch (cmd.type) {
                case CommandType::ADD:
                    handleAddCommand(matchingEngine, cmd.args);
                    break;
                    
                case CommandType::REMOVE:
                    handleRemoveCommand(orderBook, cmd.args);
                    break;
                    
                case CommandType::SHOW:
                    handleShowCommand(orderBook);
                    break;
                    
                case CommandType::TRADES:
                    handleTradesCommand(matchingEngine, cmd.args);
                    break;
                    
                case CommandType::HELP:
                    Parser::displayHelp();
                    break;
                    
                case CommandType::QUIT:
                    std::cout << "\n" << std::string(80, '=') << "\n";
                    std::cout << "                    SHUTTING DOWN EXCHANGE\n";
                    std::cout << std::string(80, '=') << "\n\n";
                    std::cout << "Final Statistics:\n";
                    std::cout << "  Total Orders in Book: " << orderBook.getOrderCount() << "\n";
                    std::cout << "  Total Trades Executed: " << matchingEngine.getTradeHistory().size() << "\n";
                    std::cout << "\nThank you for using the Stock Exchange Simulator!\n\n";
                    running = false;
                    break;
                    
                default:
                    std::cerr << "\n>>> ERROR: Unhandled command type <<<\n\n";
                    break;
            }
        } catch (const std::exception& e) {
            std::cerr << "\n>>> FATAL ERROR: " << e.what() << " <<<\n\n";
            std::cerr << "The program will continue, but please report this error.\n\n";
        } catch (...) {
            std::cerr << "\n>>> FATAL ERROR: Unknown exception occurred <<<\n\n";
            std::cerr << "The program will continue, but please report this error.\n\n";
        }
    }
    
    return 0;
}
