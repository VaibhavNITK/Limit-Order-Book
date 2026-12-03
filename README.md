# C++20 Limit Order Book Engine

A modular, deterministic limit order book written in modern C++20. It implements price-time priority (FIFO) matching, cancellations, partial fills, market order sweeping, and Immediate-or-Cancel (IOC) handling. This is an educational matching-engine project. It does not include a reproducible performance benchmark, so no latency result is claimed.

## Key Features

- Price-time priority: matches at the best available price, then by order arrival time.
- Order cancellation: uses a lookup table with stored list iterators; hash-map lookup is expected O(1) on average.
- Limit orders with GTC and IOC time-in-force options.
- Market orders that sweep available depth across price levels.
- CLI order book printer with bid/ask depth, best prices, and spread.
- Unit test suite with 22 assertions.

## Architecture

The order book stores bid and ask price levels in ordered maps. Each level holds a FIFO queue of orders, while an order lookup table supports cancellation.

## Project Structure

- include/: types, orders, trades, price levels, and order book interface
- src/: matching logic and interactive CLI demo
- tests/: order book unit tests
- Makefile and CMakeLists.txt: build configuration

## Build and Run

Requires a C++20 compiler and make or CMake.

- Run tests: make run-tests
- Run demo: make run-demo
- Clean artifacts: make clean

## Demo

The CLI prints bid/ask depth and the current best bid, best ask, and spread using example orders.

## License

MIT. See LICENSE.
