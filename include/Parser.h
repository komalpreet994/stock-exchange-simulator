#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>

/**
 * @file Parser.h
 * @brief Handles parsing and validation of user commands
 * 
 * SUPPORTED COMMANDS:
 * 
 * 1. ADD <side> <price> <quantity>
 *    - Add a new order to the book
 *    - side: BID or ASK
 *    - price: positive decimal number
 *    - quantity: positive integer
 *    Example: ADD BID 100.50 10
 * 
 * 2. REMOVE <order_id>
 *    - Remove an order from the book
 *    - order_id: positive integer
 *    Example: REMOVE 12345
 * 
 * 3. SHOW
 *    - Display the current order book
 * 
 * 4. TRADES [count]
 *    - Display recent trades
 *    - count: optional, number of trades to show (default: 10)
 *    Example: TRADES 5
 * 
 * 5. HELP
 *    - Display help information
 * 
 * 6. QUIT or EXIT
 *    - Exit the program
 */

// Enum for command types
enum class CommandType {
    ADD,
    REMOVE,
    SHOW,
    TRADES,
    HELP,
    QUIT,
    INVALID
};

// Structure to hold parsed command data
struct Command {
    CommandType type;
    std::vector<std::string> args;  // Command arguments
    std::string errorMsg;            // Error message if parsing failed
};

/**
 * @class Parser
 * @brief Parses and validates user input commands
 * 
 * The parser is responsible for:
 * - Tokenizing input strings
 * - Identifying command types
 * - Validating command arguments
 * - Providing helpful error messages
 */
class Parser {
private:
    /**
     * @brief Split a string into tokens
     * @param str The string to split
     * @return Vector of tokens
     */
    static std::vector<std::string> tokenize(const std::string& str);

    /**
     * @brief Convert string to uppercase
     * @param str The string to convert
     * @return Uppercase version of the string
     */
    static std::string toUpper(const std::string& str);

    /**
     * @brief Check if string is a valid positive number
     * @param str The string to check
     * @return true if valid positive number
     */
    static bool isValidNumber(const std::string& str);

    /**
     * @brief Check if string is a valid positive integer
     * @param str The string to check
     * @return true if valid positive integer
     */
    static bool isValidInteger(const std::string& str);

public:
    /**
     * @brief Parse a command string
     * @param input The input string to parse
     * @return Parsed command structure
     * 
     * Validates command syntax and arguments.
     * Sets errorMsg if parsing fails.
     */
    static Command parse(const std::string& input);

    /**
     * @brief Display help information
     */
    static void displayHelp();

    /**
     * @brief Display welcome message
     */
    static void displayWelcome();
};

#endif // PARSER_H
