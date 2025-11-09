# Quick Start Guide

## Build and Run

```bash
# Make run script executable (first time only)
chmod +x run.sh

# Build and run the program (from project root)
./run.sh

# Or manually compile
g++ -std=c++11 -Wall -Wextra -O2 -Iinclude src/main.cpp src/Order.cpp src/OrderBook.cpp src/MatchingEngine.cpp src/Parser.cpp -o exchange
./exchange
```

## Example Usage

```
exchange> ADD BID 100.00 10
>>> ORDER ADDED TO BOOK <<<

exchange> ADD BID 99.50 5
>>> ORDER ADDED TO BOOK <<<

exchange> ADD ASK 101.00 8
>>> ORDER ADDED TO BOOK <<<

exchange> ADD ASK 100.00 3
>>> TRADE EXECUTED <<<
Buy Order ID:  1
Sell Order ID: 4
Price:         100.00
Quantity:      3

exchange> SHOW
[Displays order book with bids, asks, and spread]

exchange> TRADES
[Displays recent trades]

exchange> REMOVE 2
>>> ORDER SUCCESSFULLY REMOVED <<<

exchange> HELP
[Shows all available commands]

exchange> QUIT
```

## Command Reference

| Command | Description | Example |
|---------|-------------|---------|
| `ADD <BID\|ASK> <price> <qty>` | Add new order | `ADD BID 100.50 10` |
| `REMOVE <order_id>` | Remove order | `REMOVE 12345` |
| `SHOW` | Display order book | `SHOW` |
| `TRADES [count]` | Show recent trades | `TRADES 5` |
| `HELP` | Show help | `HELP` |
| `QUIT` or `EXIT` | Exit program | `QUIT` |

## Key Features

✅ **Price/Time Priority** - Best prices matched first, then by time  
✅ **O(1) Operations** - Fast order lookup and cancellation  
✅ **Real-time Matching** - Automatic trade execution  
✅ **Clean Output** - Easy-to-read terminal interface  
✅ **Error Handling** - Robust input validation  

## Project Structure

```
mini-project/
├── src/                          # Source files
│   ├── main.cpp
│   ├── Order.cpp
│   ├── OrderBook.cpp
│   ├── MatchingEngine.cpp
│   └── Parser.cpp
├── include/                      # Header files
│   ├── Order.h
│   ├── OrderBook.h
│   ├── MatchingEngine.h
│   └── Parser.h
├── docs/                         # Documentation
│   ├── README.md
│   ├── QUICK_START.md (this file)
│   ├── VIVA_QUESTIONS.md
│   └── ...
├── run.sh                        # Build & run script
└── README.md                     # Project overview
```

## Understanding the Output

### Order Book Display
```
================================================================================
                          ORDER BOOK
================================================================================

ASKS (Sell Orders):
--------------------------------------------------------------------------------
  Price:   101.00 | Total Qty:      8 | Orders: 1

--------------------------------------------------------------------------------
  SPREAD: 1.00 (Bid: 100.00 | Ask: 101.00)
--------------------------------------------------------------------------------

BIDS (Buy Orders):
--------------------------------------------------------------------------------
  Price:   100.00 | Total Qty:      7 | Orders: 1
  Price:    99.50 | Total Qty:      5 | Orders: 1

================================================================================
Total Orders: 3
================================================================================
```

### Trade Execution
```
>>> TRADE EXECUTED <<<
  Buy Order ID:  1
  Sell Order ID: 4
  Price:         100.00
  Quantity:      3
--------------------------------------------------
```

## Tips

1. **Order IDs** are auto-generated starting from 1
2. **Prices** can be decimals (e.g., 100.50)
3. **Quantities** must be positive integers
4. **Commands** are case-insensitive
5. **Spread** shows the gap between best bid and ask

## Troubleshooting

**Build fails?**
- Ensure you have g++ installed: `g++ --version`
- Check C++11 support: Should be available in modern compilers

**Command not recognized?**
- Type `HELP` to see all commands
- Check command syntax (e.g., `ADD BID 100 10` not `ADD 100 10`)

**Order not found?**
- Use `SHOW` to see all orders and their IDs
- Remember order IDs are auto-generated

## Next Steps

1. Read `README.md` for detailed documentation
2. Study `VIVA_QUESTIONS.md` for exam preparation
3. Examine the source code to understand implementation
4. Try different scenarios to see matching in action

Happy Trading! 📈
