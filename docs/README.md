# Stock Exchange Simulator

A high-performance, terminal-based stock exchange simulator implementing a price/time priority order book with optimized matching engine.

## Features

- **Price/Time Priority Order Book**: Orders are matched based on best price first, then by time (FIFO)
- **O(1) Price Level Access**: Optimized data structures for instant access to best bid/ask
- **O(1) Order Cancellation**: Fast order removal using hash map lookups
- **Real-time Matching**: Automatic order matching and trade execution
- **Clean Terminal Interface**: Easy-to-read output with execution messages
- **Comprehensive Error Handling**: Robust exception handling and input validation

## Architecture

### Components

1. **Order** (`Order.h`, `Order.cpp`)
   - Represents a single buy/sell order
   - Contains: order ID, side (BID/ASK), price, quantity, timestamp

2. **OrderBook** (`OrderBook.h`, `OrderBook.cpp`)
   - Maintains all orders with price/time priority
   - Uses optimized data structures for O(1) operations
   - Displays order book in clean format

3. **MatchingEngine** (`MatchingEngine.h`, `MatchingEngine.cpp`)
   - Handles order matching logic
   - Executes trades when orders cross
   - Maintains trade history

4. **Parser** (`Parser.h`, `Parser.cpp`)
   - Parses and validates user commands
   - Provides helpful error messages
   - Supports multiple command types

5. **Main** (`main.cpp`)
   - Orchestrates program flow
   - Handles user interaction
   - Implements command loop

### Data Structures

The order book uses a combination of data structures for optimal performance:

1. **`std::map<double, std::list<Order>>`** for price levels
   - Automatically maintains sorted order
   - Descending for bids (highest first)
   - Ascending for asks (lowest first)
   - O(log n) insertion, O(1) access to best bid/ask

2. **`std::list<Order>`** for orders at each price level
   - Maintains time priority (FIFO)
   - O(1) insertion at back
   - O(1) deletion with iterator

3. **`std::unordered_map<order_id, OrderLocation>`** for fast lookup
   - O(1) average case lookup by order ID
   - Stores iterator to order for O(1) deletion
   - Enables instant order cancellation

## Building and Running

### Prerequisites

- C++11 compatible compiler (g++, clang++)

### Quick Start

```bash
# Make the run script executable
chmod +x run.sh

# Build and run
./run.sh
```

### Manual Build

```bash
# Compile all source files
g++ -std=c++11 -Wall -Wextra -O2 main.cpp Order.cpp OrderBook.cpp MatchingEngine.cpp Parser.cpp -o exchange

# Run the program
./exchange

# Clean build artifacts
rm -f exchange *.o
```

## Usage

### Available Commands

1. **ADD** - Add a new order
   ```
   ADD <BID|ASK> <price> <quantity>
   Example: ADD BID 100.50 10
   Example: ADD ASK 101.00 5
   ```

2. **REMOVE** - Remove an order
   ```
   REMOVE <order_id>
   Example: REMOVE 12345
   ```

3. **SHOW** - Display the order book
   ```
   SHOW
   ```

4. **TRADES** - Display recent trades
   ```
   TRADES [count]
   Example: TRADES 5
   ```

5. **HELP** - Display help information
   ```
   HELP
   ```

6. **QUIT/EXIT** - Exit the program
   ```
   QUIT
   EXIT
   ```

### Example Session

```
exchange> ADD BID 100.00 10
>>> ORDER ADDED TO BOOK <<<

exchange> ADD BID 99.50 5
>>> ORDER ADDED TO BOOK <<<

exchange> ADD ASK 101.00 8
>>> ORDER ADDED TO BOOK <<<

exchange> SHOW
[Displays order book]

exchange> ADD ASK 100.00 3
>>> TRADE EXECUTED <<<
Buy Order ID:  1
Sell Order ID: 4
Price:         100.00
Quantity:      3

exchange> TRADES
[Displays recent trades]

exchange> QUIT
```

## Technical Details

### Matching Algorithm

When a new order arrives:
1. Check if it crosses with opposite side (bid price ≥ ask price)
2. Match with best price on opposite side
3. At each price level, match in time priority (FIFO)
4. Continue until order is filled or no more matches exist
5. Add remaining quantity to order book

### Time Complexity

- **Add Order**: O(log n) - map insertion
- **Remove Order**: O(1) - hash map lookup + list deletion
- **Get Best Bid/Ask**: O(1) - first element of sorted map
- **Get Price Level**: O(1) when accessing best bid/ask, O(log n) for arbitrary level
- **Match Order**: O(m) where m is number of orders matched

### Space Complexity

- O(n) where n is the number of orders in the book
- Each order is stored once in the list and once in the hash map

## C++11 Features Used

- **Auto type inference**: `auto it = map.begin()`
- **Range-based for loops**: `for (const auto& order : orders)`
- **nullptr**: Type-safe null pointer
- **Enum class**: Strongly-typed enumerations
- **Smart pointers**: (Can be extended with `std::shared_ptr` if needed)
- **Lambda functions**: (Can be added for custom comparators)
- **Move semantics**: Implicit in STL containers

## Error Handling

The program includes comprehensive error handling:
- Input validation for all commands
- Exception handling for parsing errors
- Bounds checking for numeric inputs
- Duplicate order ID detection
- Order not found handling
- Graceful degradation on errors

## Future Enhancements

Possible extensions:
- Multiple stock symbols
- Order types (limit, market, stop-loss)
- Partial order modification
- Persistent storage (save/load order book)
- Network interface for remote trading
- Performance metrics and statistics
- Graphical visualization

## Author

Created as a C++ mini-project demonstrating:
- Object-oriented design
- Data structure optimization
- Algorithm implementation
- Clean code practices
- Error handling
- User interface design

## License

This is an educational project for learning purposes.
