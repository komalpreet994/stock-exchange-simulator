# Stock Exchange Simulator

A C++ project simulating a stock exchange with price/time priority order book and optimized matching engine.

## 📁 Project Structure

```
mini-project/
├── src/                    # Source files (.cpp)
│   ├── main.cpp
│   ├── Order.cpp
│   ├── OrderBook.cpp
│   ├── MatchingEngine.cpp
│   └── Parser.cpp
│
├── include/                # Header files (.h)
│   ├── Order.h
│   ├── OrderBook.h
│   ├── MatchingEngine.h
│   └── Parser.h
│
├── docs/                   # Documentation
│   ├── README.md           # Detailed documentation
│   ├── QUICK_START.md      # Quick reference
│   ├── VIVA_QUESTIONS.md   # 45+ viva Q&A
│   ├── PROJECT_SUMMARY.md  # Technical summary
│   ├── INDEX.md            # Navigation guide
│   ├── COMPLETION_REPORT.md
│   └── test_commands.txt   # Test commands
│
├── run.sh                  # Build and run script
└── exchange                # Executable (after build)
```

## 🚀 Quick Start

```bash
# Make script executable (first time only)
chmod +x run.sh

# Build and run
./run.sh
```

## 🔨 Manual Build

```bash
# Compile
g++ -std=c++11 -Wall -Wextra -O2 -Iinclude src/main.cpp src/Order.cpp src/OrderBook.cpp src/MatchingEngine.cpp src/Parser.cpp -o exchange

# Run
./exchange

# Clean
rm -f exchange *.o
```

## 📚 Documentation

All detailed documentation is in the `docs/` folder:

- **docs/QUICK_START.md** - Quick reference guide
- **docs/README.md** - Complete project documentation
- **docs/VIVA_QUESTIONS.md** - 45+ viva questions with answers
- **docs/PROJECT_SUMMARY.md** - Technical overview
- **docs/INDEX.md** - Navigation guide

## ✨ Features

- Price/time priority order book
- O(1) order cancellation
- O(1) price level access
- Real-time matching engine
- Clean terminal interface
- Comprehensive error handling

## 🎯 Commands

```
ADD BID 100.00 10     # Add buy order
ADD ASK 101.00 5      # Add sell order
SHOW                  # Display order book
TRADES                # Show recent trades
REMOVE <id>           # Remove order
HELP                  # Show help
QUIT                  # Exit
```

## 📖 Learn More

Start with `docs/QUICK_START.md` for a quick introduction, or read `docs/README.md` for complete documentation.

For viva preparation, see `docs/VIVA_QUESTIONS.md` with 45+ questions and detailed answers.

---

**C++ Mini-Project** | Data Structures & Algorithms | C++11 Standard
