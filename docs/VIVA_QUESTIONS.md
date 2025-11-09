# Stock Exchange Simulator - Viva Questions and Answers

## Table of Contents
1. [Conceptual Questions](#conceptual-questions)
2. [Data Structure Questions](#data-structure-questions)
3. [Algorithm Questions](#algorithm-questions)
4. [C++ Specific Questions](#c-specific-questions)
5. [Design Questions](#design-questions)
6. [Complexity Analysis](#complexity-analysis)
7. [Practical Questions](#practical-questions)

---

## Conceptual Questions

### Q1: What is a stock exchange order book?
**Answer:** An order book is a list of buy (bid) and sell (ask) orders for a specific security or financial instrument, organized by price level. It shows the supply and demand at different price points and is used to match buyers with sellers.

### Q2: What is price/time priority?
**Answer:** Price/time priority is a matching rule where:
- **Price Priority**: Orders with better prices are matched first (higher prices for bids, lower prices for asks)
- **Time Priority**: Among orders at the same price level, earlier orders (by timestamp) are matched first (FIFO - First In, First Out)

### Q3: What is the difference between a BID and an ASK?
**Answer:** 
- **BID**: A buy order - someone wants to purchase stock at a specified price
- **ASK**: A sell order - someone wants to sell stock at a specified price
- A trade occurs when a bid price is greater than or equal to an ask price

### Q4: What is the spread in an order book?
**Answer:** The spread is the difference between the best (lowest) ask price and the best (highest) bid price. It represents the gap between what buyers are willing to pay and what sellers are willing to accept.

### Q5: What happens when orders "cross"?
**Answer:** Orders cross when a bid price is greater than or equal to an ask price. When this happens, a trade is executed at the price of the passive order (the order that was in the book first). The matching engine automatically matches these orders.

---

## Data Structure Questions

### Q6: Why did you use `std::map` for price levels?
**Answer:** 
- `std::map` maintains sorted order automatically (Red-Black Tree implementation)
- For bids: Used `std::greater<double>` comparator for descending order (highest bid first)
- For asks: Used default `std::less<double>` for ascending order (lowest ask first)
- Provides O(log n) insertion and O(1) access to best bid/ask (first element)
- Allows efficient iteration through price levels

### Q7: Why did you use `std::list` for orders at each price level?
**Answer:**
- Maintains insertion order naturally (time priority)
- O(1) insertion at the back (when adding new orders)
- O(1) deletion when we have an iterator (when matching/canceling orders)
- No random access needed - we always process from front (FIFO)
- Efficient for frequent insertions and deletions at both ends

### Q8: Why did you use `std::unordered_map` for order lookup?
**Answer:**
- Provides O(1) average case lookup by order ID
- Stores iterator to the order's position in the list
- Enables O(1) order cancellation (lookup + iterator-based deletion)
- Hash map is ideal when we need fast key-based access without ordering

### Q9: Could you use a different data structure? What are the trade-offs?
**Answer:**
**Alternative 1: `std::priority_queue`**
- Pros: O(1) access to best price
- Cons: No efficient way to cancel orders, no iteration through levels

**Alternative 2: Array/Vector**
- Pros: Cache-friendly, simple
- Cons: O(n) insertion, O(n) deletion, hard to maintain sorted order

**Alternative 3: Skip List**
- Pros: Probabilistic O(log n) operations, simpler than Red-Black trees
- Cons: Not in C++ STL, would need custom implementation

**Current choice balances**: Fast access, efficient updates, and STL availability.

### Q10: What is the space complexity of your order book?
**Answer:** O(n) where n is the number of orders
- Each order is stored once in a `std::list` (at its price level)
- Each order has one entry in the `std::unordered_map` (for lookup)
- Price levels in `std::map` are O(p) where p is number of distinct prices
- Total: O(n + p) ≈ O(n) since p ≤ n

---

## Algorithm Questions

### Q11: Explain the matching algorithm for a BID order.
**Answer:**
1. Start with the best (lowest) ask price
2. Check if bid price ≥ ask price (orders cross?)
3. If yes, match with first order in that ask level (time priority)
4. Execute trade for minimum of (bid quantity, ask quantity)
5. Update/remove orders based on filled quantities
6. Move to next ask level if current level exhausted
7. Repeat until bid is fully filled or no more matching asks
8. Add remaining bid quantity to book

### Q12: How do you ensure time priority?
**Answer:**
- Each order gets a timestamp when created (`std::time(nullptr)`)
- Orders at same price level are stored in a `std::list`
- New orders are added to the back of the list (`push_back`)
- Matching always starts from the front of the list (`begin()`)
- This ensures FIFO (First In, First Out) processing

### Q13: What happens when an order is partially filled?
**Answer:**
1. Calculate execution quantity: `min(incoming_qty, resting_qty)`
2. Execute trade for that quantity
3. Update resting order's quantity: `resting_qty -= exec_qty`
4. If resting order still has quantity > 0, keep it in the book
5. If incoming order still has quantity > 0, continue matching
6. Otherwise, remove the fully filled order from the book

### Q14: How do you handle order cancellation?
**Answer:**
1. Lookup order ID in `std::unordered_map` - O(1)
2. Retrieve stored `OrderLocation` (price, iterator, side)
3. Find the price level in appropriate map (bid/ask)
4. Use stored iterator to delete from list - O(1)
5. Remove empty price levels to keep book clean
6. Remove entry from hash map
Total: O(1) average case

### Q15: What is the worst-case scenario for matching?
**Answer:**
- Incoming order matches with many small orders at multiple price levels
- Example: Large bid matching with 1000 small asks
- Time complexity: O(m) where m is number of orders matched
- In practice, m is usually small
- Worst case: O(n) if incoming order matches all opposite side orders

---

## C++ Specific Questions

### Q16: What C++11 features did you use and why?
**Answer:**
1. **`auto` keyword**: Type inference for iterators (`auto it = map.begin()`)
2. **Range-based for loops**: Cleaner iteration (`for (const auto& order : orders)`)
3. **`nullptr`**: Type-safe null pointer instead of NULL
4. **Enum class**: Strongly-typed enums (`enum class OrderSide`)
5. **`std::time_t`**: Standard time representation
6. **Move semantics**: Implicit in STL containers for efficiency

### Q17: Why did you use references vs pointers?
**Answer:**
- **References** (`OrderBook& book`): 
  - When object must exist (not null)
  - Cleaner syntax (no dereferencing)
  - Used in MatchingEngine constructor
  
- **Pointers** (`const Order* getBestBid()`):
  - When value might not exist (can return `nullptr`)
  - Used for optional return values
  - Indicates "may be null" to caller

### Q18: Explain the use of `const` in your code.
**Answer:**
- **`const` methods** (`getPrice() const`): Promise not to modify object state
- **`const` parameters** (`const Order& order`): Pass by reference without copying, prevent modification
- **`const` return** (`const Order* getBestBid() const`): Return pointer to const, prevent modification through pointer
- Enables compiler optimizations and prevents bugs

### Q19: Why did you use `std::greater<double>` for bids?
**Answer:**
- `std::map` by default sorts in ascending order (smallest first)
- For bids, we want highest price first (descending order)
- `std::greater<double>` is a comparator that reverses the order
- This ensures best bid (highest price) is always at `begin()`

### Q20: What is the purpose of the `explicit` keyword in the constructor?
**Answer:**
```cpp
explicit MatchingEngine(OrderBook& book);
```
- Prevents implicit conversions
- Without `explicit`: `MatchingEngine engine = orderBook;` would compile
- With `explicit`: Must use `MatchingEngine engine(orderBook);`
- Prevents accidental conversions and makes code more explicit

---

## Design Questions

### Q21: Why did you separate the code into multiple files?
**Answer:**
- **Modularity**: Each component has a single responsibility
- **Maintainability**: Easy to find and modify specific functionality
- **Reusability**: Components can be used independently
- **Compilation**: Changes to one file don't require recompiling everything
- **Readability**: Smaller files are easier to understand

### Q22: What design patterns did you use?
**Answer:**
1. **Separation of Concerns**: Order, OrderBook, MatchingEngine, Parser are separate
2. **Single Responsibility Principle**: Each class has one job
3. **Encapsulation**: Private data members, public interface
4. **Dependency Injection**: MatchingEngine takes OrderBook reference
5. **Command Pattern**: Parser converts strings to Command objects

### Q23: How would you extend this to support multiple stocks?
**Answer:**
1. Add a `symbol` field to Order class
2. Create a `std::unordered_map<std::string, OrderBook>` to map symbol to order book
3. Modify commands to include symbol: `ADD AAPL BID 100.00 10`
4. Create separate MatchingEngine for each symbol or modify to handle multiple books
5. Update display to show symbol information

### Q24: How would you add market orders (execute at any price)?
**Answer:**
1. Add `OrderType` enum: `LIMIT`, `MARKET`
2. For market orders, set price to extreme value:
   - Market BID: price = infinity (will match any ask)
   - Market ASK: price = 0 (will match any bid)
3. Modify matching logic to handle market orders specially
4. Market orders should execute immediately or be rejected (no resting)

### Q25: How would you make this thread-safe for concurrent access?
**Answer:**
1. Add `std::mutex` to OrderBook class
2. Lock mutex in all public methods (`std::lock_guard<std::mutex>`)
3. Use reader-writer locks for better performance (multiple readers, single writer)
4. Consider lock-free data structures for high-frequency trading
5. Implement message queue for order submission
6. Use thread pool for parallel order processing

---

## Complexity Analysis

### Q26: What is the time complexity of adding an order?
**Answer:**
- Lookup in hash map to check duplicate: O(1)
- Insert into `std::map` (price level): O(log p) where p = number of price levels
- Insert into `std::list` (at price level): O(1)
- Insert into hash map: O(1)
- **Total: O(log p)** where p ≤ n (number of orders)

### Q27: What is the time complexity of removing an order?
**Answer:**
- Lookup in hash map: O(1)
- Delete from `std::list` using iterator: O(1)
- Delete from `std::map` if level empty: O(log p)
- Delete from hash map: O(1)
- **Total: O(1) average case** (amortized O(log p) if we count map cleanup)

### Q28: What is the time complexity of getting the best bid/ask?
**Answer:**
- Access first element of `std::map`: O(1)
- Access first element of `std::list`: O(1)
- **Total: O(1)**
This is why we chose `std::map` - constant time access to best prices!

### Q29: How did you achieve O(1) price level access?
**Answer:**
- For **best bid/ask**: `std::map::begin()` is O(1) since it's the first element
- For **arbitrary price level**: `std::map::find(price)` is O(log p)
- The question likely refers to best bid/ask, which is O(1)
- We maintain sorted order, so best prices are always at the front

### Q30: What is the space-time tradeoff in your design?
**Answer:**
- **Extra Space**: Store each order twice (list + hash map)
- **Time Saved**: O(1) order lookup and cancellation instead of O(n)
- **Tradeoff**: 2x space for much faster operations
- **Justification**: In trading, speed is critical; memory is cheap
- **Alternative**: Single storage would save space but make cancellation O(n)

---

## Practical Questions

### Q31: How do you handle floating-point precision issues with prices?
**Answer:**
Current implementation uses `double` which can have precision issues.
**Better approaches:**
1. Use fixed-point arithmetic (store price in cents as `long long`)
2. Use a decimal library for exact decimal representation
3. Define epsilon for price comparisons: `abs(price1 - price2) < 0.01`
4. In production: Use integer representation (price × 10000)

### Q32: What happens if two orders have the same timestamp?
**Answer:**
- `std::time(nullptr)` has 1-second resolution
- Multiple orders in same second get same timestamp
- Time priority is maintained by insertion order in `std::list`
- Orders are added to back of list (`push_back`)
- Matching starts from front (`begin()`)
- So even with same timestamp, FIFO is maintained by list order

### Q33: How do you validate user input?
**Answer:**
1. **Tokenization**: Split input by whitespace
2. **Command validation**: Check against known commands
3. **Argument count**: Verify correct number of arguments
4. **Type validation**: 
   - `isValidNumber()` for prices (positive decimals)
   - `isValidInteger()` for quantities and IDs (positive integers)
5. **Range validation**: Check for positive values
6. **Error messages**: Provide clear feedback on what's wrong

### Q34: Why did you use unsigned types for quantity and order ID?
**Answer:**
- **Quantity**: Can't be negative (can't buy -5 shares)
- **Order ID**: Always positive, starts from 1
- **Benefits**:
  - Prevents negative values at type level
  - Doubles the positive range (no sign bit)
  - Makes intent clear in code
- **Tradeoff**: Must be careful with arithmetic (underflow wraps around)

### Q35: How would you test this system?
**Answer:**
**Unit Tests:**
1. Test Order creation and getters
2. Test OrderBook add/remove operations
3. Test matching engine with various scenarios
4. Test parser with valid/invalid inputs

**Integration Tests:**
1. Test full order flow (add → match → execute)
2. Test edge cases (empty book, single order, etc.)
3. Test error handling

**Scenarios:**
1. Simple match: 1 bid + 1 ask
2. Partial fill: Large order matching small orders
3. Multiple price levels
4. Order cancellation
5. No match scenarios
6. Concurrent orders (if multi-threaded)

### Q36: What are the limitations of this implementation?
**Answer:**
1. **Single stock**: Only one security supported
2. **Order types**: Only limit orders, no market/stop orders
3. **Single-threaded**: No concurrent access support
4. **In-memory**: No persistence, data lost on exit
5. **No authentication**: Anyone can cancel any order
6. **No order modification**: Must cancel and re-add
7. **Floating-point prices**: Precision issues possible
8. **No regulatory features**: No circuit breakers, position limits, etc.

### Q37: How would you optimize for high-frequency trading?
**Answer:**
1. **Lock-free data structures**: Avoid mutex contention
2. **Memory pools**: Pre-allocate order objects
3. **Cache optimization**: Align data structures to cache lines
4. **SIMD instructions**: Vectorize matching operations
5. **Kernel bypass networking**: Direct hardware access
6. **CPU pinning**: Dedicate cores to matching engine
7. **Minimize allocations**: Reuse objects, avoid dynamic allocation
8. **Profile and optimize**: Use profiler to find bottlenecks

### Q38: Explain the error handling strategy.
**Answer:**
**Levels of error handling:**
1. **Input validation** (Parser): Catch errors before processing
2. **Business logic validation**: Check order ID uniqueness, existence
3. **Exception handling**: Try-catch blocks in main loop
4. **Graceful degradation**: Continue running after errors
5. **User feedback**: Clear error messages

**Types of errors handled:**
- Invalid command syntax
- Invalid data types (non-numeric price)
- Invalid values (negative quantity)
- Order not found
- Duplicate order ID
- Parsing exceptions
- Unknown exceptions

### Q39: How would you add logging and monitoring?
**Answer:**
1. **Logging levels**: DEBUG, INFO, WARN, ERROR
2. **Log events**:
   - Order submissions
   - Trade executions
   - Order cancellations
   - Errors and exceptions
3. **Metrics**:
   - Orders per second
   - Trades per second
   - Average matching time
   - Order book depth
4. **Implementation**:
   - Use logging library (spdlog, log4cpp)
   - Write to file with rotation
   - Send to monitoring system (Prometheus, Grafana)

### Q40: What did you learn from this project?
**Answer:**
1. **Data structure selection**: Choosing right structures for performance
2. **Algorithm design**: Implementing price/time priority matching
3. **C++ best practices**: const correctness, RAII, STL usage
4. **Software architecture**: Separation of concerns, modularity
5. **Error handling**: Robust exception handling and validation
6. **User interface**: Clean terminal output and command parsing
7. **Documentation**: Writing clear comments and README
8. **Real-world systems**: Understanding how trading systems work

---

## Advanced Questions

### Q41: How would you implement order modification?
**Answer:**
**Approach 1: Cancel and Replace**
- Cancel old order, add new order
- Simple but loses time priority

**Approach 2: In-place Modification**
- Allow quantity decrease without losing time priority
- Price changes must lose time priority (move to back)
- Implementation:
  ```cpp
  bool modifyOrder(orderId, newPrice, newQty) {
      if (newPrice != oldPrice) {
          // Price change: cancel and re-add
          removeOrder(orderId);
          addOrder(newOrder);
      } else if (newQty < oldQty) {
          // Quantity decrease: update in place
          order.setQuantity(newQty);
      } else {
          // Quantity increase: not allowed (or lose priority)
          return false;
      }
  }
  ```

### Q42: How would you implement a matching engine for a dark pool?
**Answer:**
**Dark Pool**: Trading venue where orders are not displayed publicly

**Changes needed:**
1. **Hide order book**: Don't display individual orders
2. **Aggregate levels**: Show total quantity at each price, not individual orders
3. **Anonymous matching**: Don't reveal order IDs in trades
4. **Minimum quantity**: Only execute if minimum size met
5. **Midpoint matching**: Match at midpoint of bid-ask spread
6. **Time-based auctions**: Batch orders and match periodically

### Q43: Explain how you would add iceberg orders.
**Answer:**
**Iceberg Order**: Large order with only a portion visible

**Implementation:**
1. Add fields to Order:
   ```cpp
   unsigned int displayQuantity;  // Visible portion
   unsigned int hiddenQuantity;   // Hidden portion
   ```
2. Show only `displayQuantity` in order book
3. When display portion fills:
   - Replenish from hidden quantity
   - Move to back of queue (lose time priority)
4. Continue until total quantity filled

### Q44: How would you implement a stop-loss order?
**Answer:**
**Stop-Loss**: Order triggered when price reaches a certain level

**Implementation:**
1. Create separate storage for stop orders
2. Monitor trade prices (last traded price)
3. When trigger price reached:
   - Convert stop order to market/limit order
   - Submit to matching engine
4. Data structure:
   ```cpp
   struct StopOrder {
       Order order;
       double triggerPrice;
       bool isTriggered;
   };
   std::map<double, std::list<StopOrder>> stopOrders;
   ```

### Q45: How would you implement order book snapshots?
**Answer:**
**Snapshot**: Point-in-time view of order book

**Implementation:**
1. **Serialization**:
   ```cpp
   struct Snapshot {
       std::time_t timestamp;
       std::vector<PriceLevel> bids;
       std::vector<PriceLevel> asks;
   };
   ```
2. **Capture**: Iterate through price levels, copy data
3. **Storage**: Write to file or database
4. **Restore**: Rebuild order book from snapshot
5. **Incremental updates**: Store only changes since last snapshot

---

## Tips for Viva

1. **Understand the "why"**: Don't just memorize - understand why you made each design choice
2. **Know the tradeoffs**: Every decision has pros and cons - be ready to discuss them
3. **Be honest**: If you don't know something, say so and explain how you'd find out
4. **Connect to theory**: Relate your implementation to data structures and algorithms concepts
5. **Think practically**: Consider real-world constraints and requirements
6. **Be ready to code**: You might be asked to implement a feature on the spot
7. **Know the complexity**: Be able to analyze time and space complexity of your operations
8. **Understand the domain**: Know basic trading terminology and concepts

Good luck with your viva! 🚀
