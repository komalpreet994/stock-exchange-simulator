# Stock Exchange Simulator - File Index

## 📁 Project Files Overview

### 🔧 Source Code (C++ Implementation)

**Header Files (include/):**
| File | Lines | Purpose |
|------|-------|---------|
| **Order.h** | ~60 | Order class definition with fields and methods |
| **OrderBook.h** | ~120 | OrderBook class with optimized data structures |
| **MatchingEngine.h** | ~90 | Matching engine interface and trade structure |
| **Parser.h** | ~70 | Command parser interface |

**Source Files (src/):**
| File | Lines | Purpose |
|------|-------|---------|
| **Order.cpp** | ~30 | Order class implementation |
| **OrderBook.cpp** | ~200 | OrderBook implementation with O(1) operations |
| **MatchingEngine.cpp** | ~250 | Price/time priority matching algorithm |
| **Parser.cpp** | ~180 | Command parsing and validation logic |
| **main.cpp** | ~180 | Main program with user interface |

**Total Source Code**: ~1,180 lines

---

### 🔨 Build System

| File | Purpose |
|------|---------|
| **run.sh** | Automated build and run script with colored output |

---

### 📚 Documentation (docs/)

| File | Content | Best For |
|------|---------|----------|
| **README.md** | Complete project documentation | Understanding the project |
| **QUICK_START.md** | Quick reference guide | Getting started fast |
| **PROJECT_SUMMARY.md** | Technical summary & highlights | Overview & portfolio |
| **VIVA_QUESTIONS.md** | 45+ Q&A for exam prep | Viva preparation |
| **INDEX.md** | This file - navigation guide | Finding what you need |
| **COMPLETION_REPORT.md** | Project completion details | Final review |
| **test_commands.txt** | Sample test commands | Testing the program |

---

## 🗺️ Navigation Guide

### "I want to..."

#### ...understand the project quickly
→ Start with **QUICK_START.md**

#### ...prepare for viva/exam
→ Read **VIVA_QUESTIONS.md** (45+ questions with detailed answers)

#### ...understand the implementation
→ Read source files in this order:
1. **include/Order.h** - Basic order structure
2. **include/OrderBook.h** - Data structure design (read comments!)
3. **include/MatchingEngine.h** - Matching algorithm
4. **include/Parser.h** - Command interface
5. **src/main.cpp** - Program flow

#### ...see technical details
→ Check **PROJECT_SUMMARY.md** for architecture and complexity analysis

#### ...build and run
→ Use **run.sh** script

#### ...modify the code
→ Read **README.md** for architecture, then modify relevant source files

---

## 📖 Reading Order for Learning

### Beginner Path
1. **docs/QUICK_START.md** - Get familiar with commands
2. **include/Order.h** - Understand what an order is
3. **src/main.cpp** - See how the program works
4. Run the program and try commands
5. **docs/VIVA_QUESTIONS.md** - Test your understanding

### Intermediate Path
1. **docs/README.md** - Full documentation
2. **include/OrderBook.h** - Study data structure choices (important!)
3. **src/OrderBook.cpp** - See implementation
4. **src/MatchingEngine.cpp** - Understand matching logic
5. **docs/PROJECT_SUMMARY.md** - See the big picture

### Advanced Path
1. **docs/PROJECT_SUMMARY.md** - Architecture overview
2. Read all header files (include/*.h) - Understand interfaces
3. Read all implementation files (src/*.cpp) - Study algorithms
4. **docs/VIVA_QUESTIONS.md** - Deep dive into advanced questions
5. Think about extensions and optimizations

---

## 🎯 Key Concepts by File

### Order.h / Order.cpp
- Order representation
- Order sides (BID/ASK)
- Timestamp for time priority
- **Key Learning**: Basic data modeling

### OrderBook.h / OrderBook.cpp
- **std::map** for sorted price levels
- **std::list** for time priority (FIFO)
- **std::unordered_map** for O(1) lookup
- **Key Learning**: Data structure optimization

### MatchingEngine.h / MatchingEngine.cpp
- Price/time priority algorithm
- Trade execution
- Partial fills handling
- **Key Learning**: Algorithm design

### Parser.h / Parser.cpp
- Command tokenization
- Input validation
- Error handling
- **Key Learning**: User input processing

### main.cpp
- Program orchestration
- Command loop
- Exception handling
- **Key Learning**: Program structure

---

## 🔍 Finding Specific Topics

### Data Structures
- **Map usage**: OrderBook.h (lines with std::map)
- **List usage**: OrderBook.h (lines with std::list)
- **Hash map**: OrderBook.h (std::unordered_map)
- **Explanation**: VIVA_QUESTIONS.md Q6-Q10

### Algorithms
- **Matching logic**: MatchingEngine.cpp (matchBid, matchAsk functions)
- **Time priority**: OrderBook.cpp (addOrder function)
- **Explanation**: VIVA_QUESTIONS.md Q11-Q15

### C++11 Features
- **Auto**: Throughout .cpp files
- **Enum class**: Order.h (OrderSide)
- **nullptr**: OrderBook.cpp (return statements)
- **Explanation**: VIVA_QUESTIONS.md Q16-Q20

### Complexity Analysis
- **O(1) operations**: OrderBook.h (comments)
- **Time complexity**: PROJECT_SUMMARY.md (Complexity Analysis section)
- **Explanation**: VIVA_QUESTIONS.md Q26-Q30

### Error Handling
- **Validation**: Parser.cpp (parse function)
- **Exceptions**: main.cpp (try-catch blocks)
- **Explanation**: VIVA_QUESTIONS.md Q38

---

## 📊 Code Statistics

```
Source Files:       9 files
Header Files:       5 files
Implementation:     4 files
Main Program:       1 file

Total Lines:        ~1,180 lines of code
Comments:           ~300 lines
Documentation:      ~1,500 lines

Build Files:        2 files (Makefile, run.sh)
Documentation:      5 files (README, guides, Q&A)
```

---

## 🚀 Quick Commands Reference

```bash
# First time setup
chmod +x run.sh

# Build and run (from project root)
./run.sh

# Or manually compile
g++ -std=c++11 -Wall -Wextra -O2 -Iinclude src/main.cpp src/Order.cpp src/OrderBook.cpp src/MatchingEngine.cpp src/Parser.cpp -o exchange
./exchange

# Clean
rm -f exchange *.o
```

---

## 💡 Tips for Understanding the Code

1. **Start with headers (.h)** - They show the interface and design
2. **Read comments** - Extensive documentation in code
3. **Follow data flow** - Order → OrderBook → MatchingEngine
4. **Understand "why"** - Comments explain design choices
5. **Run the program** - See it in action
6. **Modify and test** - Best way to learn

---

## 🎓 Viva Preparation Checklist

- [ ] Read QUICK_START.md
- [ ] Understand Order structure (Order.h)
- [ ] Understand data structures (OrderBook.h comments)
- [ ] Understand matching algorithm (MatchingEngine.cpp)
- [ ] Know time complexity of each operation
- [ ] Can explain why each data structure was chosen
- [ ] Read VIVA_QUESTIONS.md (all 45+ questions)
- [ ] Can explain price/time priority
- [ ] Understand error handling approach
- [ ] Can discuss possible extensions

---

## 📞 Quick Reference

### Most Important Files for Viva
1. **VIVA_QUESTIONS.md** - Must read!
2. **OrderBook.h** - Data structure design
3. **MatchingEngine.cpp** - Algorithm implementation
4. **PROJECT_SUMMARY.md** - Technical overview

### Most Important Concepts
1. Price/time priority
2. O(1) price level access
3. Data structure choices
4. Matching algorithm
5. Time complexity analysis

---

## 🎯 Project Highlights

✅ **1,180+ lines** of well-commented C++ code  
✅ **O(1)** order cancellation and price level access  
✅ **9 source files** with clean separation of concerns  
✅ **45+ viva questions** with detailed answers  
✅ **4 documentation files** covering all aspects  
✅ **Comprehensive error handling** at multiple levels  
✅ **C++11 standard** with modern features  
✅ **Production-ready** build system  

---

## 📝 Notes

- All source files have extensive comments
- Data structure choices are explained in code
- Time complexity is documented for each operation
- Error handling is implemented at multiple layers
- Code follows C++ best practices
- Ready for demonstration and viva

---

**Happy Learning! 🚀**

For questions about specific topics, use the navigation guide above to find the relevant file.
