#!/bin/bash

###############################################################################
# Stock Exchange Simulator - Run Script
# 
# This script compiles and runs the stock exchange simulator.
# Simple compilation using g++ directly.
###############################################################################

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Print colored message
print_message() {
    local color=$1
    local message=$2
    echo -e "${color}${message}${NC}"
}

# Print header
print_header() {
    echo ""
    echo "========================================================================"
    echo "  Stock Exchange Simulator - Build & Run Script"
    echo "========================================================================"
    echo ""
}

# Check if g++ is installed
check_dependencies() {
    if ! command -v g++ &> /dev/null; then
        print_message "$RED" "ERROR: 'g++' compiler is not installed!"
        print_message "$YELLOW" "Please install a C++ compiler"
        exit 1
    fi
}

# Clean previous build
clean_build() {
    print_message "$YELLOW" "Cleaning previous build..."
    rm -f exchange *.o
}

# Build the project
build_project() {
    print_message "$YELLOW" "Compiling project..."
    
    # Simple compilation command with include path
    if g++ -std=c++11 -Wall -Wextra -O2 -Iinclude src/main.cpp src/Order.cpp src/OrderBook.cpp src/MatchingEngine.cpp src/Parser.cpp -o exchange; then
        print_message "$GREEN" "✓ Build successful!"
        return 0
    else
        print_message "$RED" "✗ Build failed!"
        print_message "$YELLOW" "Please check the error messages above."
        return 1
    fi
}

# Run the program
run_program() {
    print_message "$GREEN" "Starting Stock Exchange Simulator..."
    echo ""
    ./exchange
}

# Main execution
main() {
    print_header
    
    # Check dependencies
    check_dependencies
    
    # Clean previous build
    clean_build
    
    # Build project
    if build_project; then
        echo ""
        # Run program
        run_program
    else
        exit 1
    fi
}

# Run main function
main
