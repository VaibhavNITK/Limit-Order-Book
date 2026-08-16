# High-Performance C++20 Limit Order Book Engine

A modular, deterministic, sub-microsecond **Limit Order Book (LOB) Engine** written in modern C++20. Implements Price-Time Priority (FIFO) order matching, order cancellations, partial fills, market order sweeping, and Immediate-or-Cancel (IOC) order handling.

---

## Key Features

- **Price-Time Priority (FIFO)**: Strict execution matching prioritizing best price levels first, followed by order arrival time.
- **Fast $O(1)$ Cancellations**: Hash-map lookup (`std::unordered_map`) storing list iterators for instant order cancellations.
- **Multiple Order Types & TIFs**:
  - `LIMIT` orders (Good 'Til Cancelled - GTC & Immediate-or-Cancel - IOC)
  - `MARKET` orders (Sweeping available depth across price levels)
- **Visual Order Book Printer**: Displays Bid/Ask depth, best bid/ask prices, and current spread.
- **Comprehensive Unit Test Suite**: 22 automated unit test assertions covering edge cases.

---

## Architecture Overview

```text
               +-------------------------------------------------+
               |                  OrderBook                      |
               |                                                 |
               |   BIDS (std::map desc)    ASKS (std::map asc)   |
               |   +------------------+    +------------------+  |
               |   | Price: $100.50   |    | Price: $100.55   |  |
               |   | -> Head -> Order |    | -> Head -> Order |  |
               |   | -> Order -> Tail |    | -> Tail          |  |
               |   +------------------+    +------------------+  |
               |                                                 |
               |   Order Lookup Table: unordered_map<OrderId, ...>|
               +-------------------------------------------------+
```

---

## Project Structure

```text
.
├── include/
│   ├── Types.hpp          # OrderId, Price, Quantity, Side, OrderType, TIF
│   ├── Order.hpp          # Order struct and fill logic
│   ├── Trade.hpp          # Executed trade records
│   ├── PriceLevel.hpp     # FIFO queue per price level
│   └── OrderBook.hpp      # Primary OrderBook engine interface
├── src/
│   ├── OrderBook.cpp      # Matching logic implementation
│   └── main.cpp           # Interactive CLI demo
├── tests/
│   └── test_order_book.cpp# Unit test suite
├── Makefile               # Build script
└── CMakeLists.txt         # CMake build configuration
```

---

## Build & Run Instructions

### Prerequisites
- Modern C++ compiler supporting **C++20** (`clang++` or `g++`)
- `make` or `cmake`

### Using Makefile (Recommended)

1. **Run Unit Test Suite**:
   ```bash
   make run-tests
   ```

2. **Run Interactive Visual Demo**:
   ```bash
   make run-demo
   ```

3. **Clean Build Artifacts**:
   ```bash
   make clean
   ```

---

## Demo Output

```text
============================== LIMIT ORDER BOOK ==============================
     BID QTY |    BID PRICE ||    ASK PRICE |      ASK QTY
------------------------------------------------------------------------------
         300 |       100.20 ||       100.50 |          250
         150 |       100.10 ||       100.60 |          200
------------------------------------------------------------------------------
Best Bid: 100.200000 | Best Ask: 100.500000 | Spread: 0.300000
==============================================================================
```

---

## License

MIT License. Free to use for research and development.
