#include "Parser.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>

/**
 * @brief Split string into tokens by whitespace
 */
std::vector<std::string> Parser::tokenize(const std::string& str) {
    std::vector<std::string> tokens;
    std::istringstream iss(str);
    std::string token;
    
    while (iss >> token) {
        tokens.push_back(token);
    }
    
    return tokens;
}

/**
 * @brief Convert string to uppercase
 */
std::string Parser::toUpper(const std::string& str) {
    std::string upper = str;
    std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    return upper;
}

/**
 * @brief Check if string is a valid positive number (allows decimals)
 */
bool Parser::isValidNumber(const std::string& str) {
    if (str.empty()) return false;
    
    bool hasDecimal = false;
    size_t start = 0;
    
    // Allow leading + sign
    if (str[0] == '+') {
        start = 1;
    }
    
    if (start >= str.length()) return false;
    
    for (size_t i = start; i < str.length(); ++i) {
        if (str[i] == '.') {
            if (hasDecimal) return false;  // Multiple decimals
            hasDecimal = true;
        } else if (!std::isdigit(str[i])) {
            return false;
        }
    }
    
    // Check if it's a positive number
    try {
        double val = std::stod(str);
        return val > 0;
    } catch (...) {
        return false;
    }
}

/**
 * @brief Check if string is a valid positive integer
 */
bool Parser::isValidInteger(const std::string& str) {
    if (str.empty()) return false;
    
    size_t start = 0;
    
    // Allow leading + sign
    if (str[0] == '+') {
        start = 1;
    }
    
    if (start >= str.length()) return false;
    
    for (size_t i = start; i < str.length(); ++i) {
        if (!std::isdigit(str[i])) {
            return false;
        }
    }
    
    // Check if it's a positive integer
    try {
        long long val = std::stoll(str);
        return val > 0;
    } catch (...) {
        return false;
    }
}

/**
 * @brief Parse command string
 * 
 * Validates command syntax and arguments.
 * Returns Command structure with type and args, or error message.
 */
Command Parser::parse(const std::string& input) {
    Command cmd;
    cmd.type = CommandType::INVALID;
    
    // Tokenize input
    std::vector<std::string> tokens = tokenize(input);
    
    if (tokens.empty()) {
        cmd.errorMsg = "Empty command";
        return cmd;
    }
    
    // Get command type (case-insensitive)
    std::string cmdStr = toUpper(tokens[0]);
    
    // Parse based on command type
    if (cmdStr == "ADD") {
        // ADD <side> <price> <quantity>
        if (tokens.size() != 4) {
            cmd.errorMsg = "Invalid ADD command. Usage: ADD <BID|ASK> <price> <quantity>";
            return cmd;
        }
        
        std::string side = toUpper(tokens[1]);
        if (side != "BID" && side != "ASK") {
            cmd.errorMsg = "Invalid side. Must be BID or ASK";
            return cmd;
        }
        
        if (!isValidNumber(tokens[2])) {
            cmd.errorMsg = "Invalid price. Must be a positive number";
            return cmd;
        }
        
        if (!isValidInteger(tokens[3])) {
            cmd.errorMsg = "Invalid quantity. Must be a positive integer";
            return cmd;
        }
        
        cmd.type = CommandType::ADD;
        cmd.args = {side, tokens[2], tokens[3]};
        
    } else if (cmdStr == "REMOVE") {
        // REMOVE <order_id>
        if (tokens.size() != 2) {
            cmd.errorMsg = "Invalid REMOVE command. Usage: REMOVE <order_id>";
            return cmd;
        }
        
        if (!isValidInteger(tokens[1])) {
            cmd.errorMsg = "Invalid order ID. Must be a positive integer";
            return cmd;
        }
        
        cmd.type = CommandType::REMOVE;
        cmd.args = {tokens[1]};
        
    } else if (cmdStr == "SHOW") {
        // SHOW
        if (tokens.size() != 1) {
            cmd.errorMsg = "Invalid SHOW command. Usage: SHOW";
            return cmd;
        }
        
        cmd.type = CommandType::SHOW;
        
    } else if (cmdStr == "TRADES") {
        // TRADES [count]
        if (tokens.size() > 2) {
            cmd.errorMsg = "Invalid TRADES command. Usage: TRADES [count]";
            return cmd;
        }
        
        if (tokens.size() == 2) {
            if (!isValidInteger(tokens[1])) {
                cmd.errorMsg = "Invalid count. Must be a positive integer";
                return cmd;
            }
            cmd.args = {tokens[1]};
        } else {
            cmd.args = {"10"};  // Default count
        }
        
        cmd.type = CommandType::TRADES;
        
    } else if (cmdStr == "HELP") {
        // HELP
        cmd.type = CommandType::HELP;
        
    } else if (cmdStr == "QUIT" || cmdStr == "EXIT") {
        // QUIT or EXIT
        cmd.type = CommandType::QUIT;
        
    } else {
        cmd.errorMsg = "Unknown command: " + cmdStr + ". Type HELP for available commands";
    }
    
    return cmd;
}

/**
 * @brief Display help information
 */
void Parser::displayHelp() {
    std::cout << "\n" << std::string(80, '=') << "\n";
    std::cout << "                          HELP - AVAILABLE COMMANDS\n";
    std::cout << std::string(80, '=') << "\n\n";
    
    std::cout << "1. ADD <BID|ASK> <price> <quantity>\n";
    std::cout << "   Add a new order to the book\n";
    std::cout << "   Example: ADD BID 100.50 10\n";
    std::cout << "   Example: ADD ASK 101.00 5\n\n";
    
    std::cout << "2. REMOVE <order_id>\n";
    std::cout << "   Remove an order from the book\n";
    std::cout << "   Example: REMOVE 12345\n\n";
    
    std::cout << "3. SHOW\n";
    std::cout << "   Display the current order book\n\n";
    
    std::cout << "4. TRADES [count]\n";
    std::cout << "   Display recent trades (default: 10)\n";
    std::cout << "   Example: TRADES 5\n\n";
    
    std::cout << "5. HELP\n";
    std::cout << "   Display this help information\n\n";
    
    std::cout << "6. QUIT or EXIT\n";
    std::cout << "   Exit the program\n\n";
    
    std::cout << std::string(80, '=') << "\n\n";
}

/**
 * @brief Display welcome message
 */
void Parser::displayWelcome() {
    std::cout << "\n" << std::string(80, '=') << "\n";
    std::cout << "          STOCK EXCHANGE SIMULATOR - ORDER BOOK MATCHING ENGINE\n";
    std::cout << std::string(80, '=') << "\n\n";
    std::cout << "Welcome to the Stock Exchange Simulator!\n\n";
    std::cout << "This simulator implements a price/time priority order book with:\n";
    std::cout << "  - O(1) price level access\n";
    std::cout << "  - O(1) order cancellation\n";
    std::cout << "  - Price/time priority matching\n";
    std::cout << "  - Real-time trade execution\n\n";
    std::cout << "Type HELP to see available commands.\n";
    std::cout << std::string(80, '=') << "\n\n";
}
