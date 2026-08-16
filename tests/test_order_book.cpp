#include "OrderBook.hpp"
#include <iostream>
#include <cassert>

using namespace lob;

int g_tests_passed = 0;
int g_tests_failed = 0;

#define TEST_ASSERT(condition, message) \
    do { \
        if (condition) { \
            g_tests_passed++; \
        } else { \
            g_tests_failed++; \
            std::cerr << "  [FAIL] " << message << " (Line " << __LINE__ << ")\n"; \
        } \
    } while(0)

void test_fifo_priority() {
    std::cout << "[RUNNING] test_fifo_priority..." << std::endl;
    OrderBook book;

    // Order #1: Sell 100 @ 100.00 (Arrives first)
    book.addOrder(Order(1, Side::SELL, OrderType::LIMIT, 100.00, 100));
    // Order #2: Sell 100 @ 100.00 (Arrives second)
    book.addOrder(Order(2, Side::SELL, OrderType::LIMIT, 100.00, 100));

    // Order #3: Buy 150 @ 100.00
    auto trades = book.addOrder(Order(3, Side::BUY, OrderType::LIMIT, 100.00, 150));

    TEST_ASSERT(trades.size() == 2, "Should generate exactly 2 trades");
    TEST_ASSERT(trades[0].sellOrderId == 1 && trades[0].quantity == 100, "First trade must match Order #1 completely");
    TEST_ASSERT(trades[1].sellOrderId == 2 && trades[1].quantity == 50, "Second trade must match Order #2 partially (50 shares)");
    TEST_ASSERT(book.getVolumeAtPrice(Side::SELL, 100.00) == 50, "Remaining ask volume at 100.00 must be 50");
}

void test_partial_fill_and_residual_limit() {
    std::cout << "[RUNNING] test_partial_fill_and_residual_limit..." << std::endl;
    OrderBook book;

    // Resting Ask: Sell 100 @ 49.00
    book.addOrder(Order(1, Side::SELL, OrderType::LIMIT, 49.00, 100));

    // Incoming aggressive Buy: Buy 200 @ 50.00
    auto trades = book.addOrder(Order(2, Side::BUY, OrderType::LIMIT, 50.00, 200));

    TEST_ASSERT(trades.size() == 1, "Should execute 1 trade");
    TEST_ASSERT(trades[0].quantity == 100, "Trade quantity should be 100");
    TEST_ASSERT(trades[0].price == 49.00, "Trade execution price should be seller's resting price ($49.00)");

    // Remaining 100 shares of Order #2 should rest on Bid side at $50.00
    TEST_ASSERT(book.getBestBid().value_or(0.0) == 50.00, "Best bid price should be $50.00");
    TEST_ASSERT(book.getVolumeAtPrice(Side::BUY, 50.00) == 100, "Best bid volume should be 100");
}

void test_market_order_sweeping() {
    std::cout << "[RUNNING] test_market_order_sweeping..." << std::endl;
    OrderBook book;

    book.addOrder(Order(1, Side::SELL, OrderType::LIMIT, 10.00, 50));
    book.addOrder(Order(2, Side::SELL, OrderType::LIMIT, 10.50, 50));
    book.addOrder(Order(3, Side::SELL, OrderType::LIMIT, 11.00, 100));

    // Market Buy for 120 shares
    auto trades = book.addOrder(Order(4, Side::BUY, OrderType::MARKET, 0.0, 120));

    TEST_ASSERT(trades.size() == 3, "Market order should sweep 3 price levels");
    TEST_ASSERT(trades[0].price == 10.00 && trades[0].quantity == 50, "First trade: 50 @ 10.00");
    TEST_ASSERT(trades[1].price == 10.50 && trades[1].quantity == 50, "Second trade: 50 @ 10.50");
    TEST_ASSERT(trades[2].price == 11.00 && trades[2].quantity == 20, "Third trade: 20 @ 11.00");

    TEST_ASSERT(book.getBestAsk().value_or(0.0) == 11.00, "Best ask should now be 11.00");
    TEST_ASSERT(book.getVolumeAtPrice(Side::SELL, 11.00) == 80, "Remaining ask volume at 11.00 should be 80");
}

void test_immediate_or_cancel() {
    std::cout << "[RUNNING] test_immediate_or_cancel..." << std::endl;
    OrderBook book;

    book.addOrder(Order(1, Side::SELL, OrderType::LIMIT, 100.00, 50));

    // IOC Buy order for 100 shares
    auto trades = book.addOrder(Order(2, Side::BUY, OrderType::LIMIT, 100.00, 100, TimeInForce::IOC));

    TEST_ASSERT(trades.size() == 1 && trades[0].quantity == 50, "IOC order should match available 50 shares");
    TEST_ASSERT(!book.getBestBid().has_value(), "Unfilled IOC balance (50 shares) must NOT rest on bid book");
    TEST_ASSERT(!book.containsOrder(2), "IOC order should not be stored in order map");
}

void test_cancellation() {
    std::cout << "[RUNNING] test_cancellation..." << std::endl;
    OrderBook book;

    book.addOrder(Order(1, Side::BUY, OrderType::LIMIT, 10.00, 100));
    TEST_ASSERT(book.getVolumeAtPrice(Side::BUY, 10.00) == 100, "Volume before cancel should be 100");

    bool success = book.cancelOrder(1);
    TEST_ASSERT(success == true, "Cancel order #1 should return true");
    TEST_ASSERT(book.getVolumeAtPrice(Side::BUY, 10.00) == 0, "Volume after cancel should be 0");
    TEST_ASSERT(!book.getBestBid().has_value(), "Best bid should be empty after cancellation");
}

int main() {
    std::cout << "=======================================================\n";
    std::cout << "         RUNNING LOB ENGINE UNIT TEST SUITE            \n";
    std::cout << "=======================================================\n";

    test_fifo_priority();
    test_partial_fill_and_residual_limit();
    test_market_order_sweeping();
    test_immediate_or_cancel();
    test_cancellation();

    std::cout << "-------------------------------------------------------\n";
    std::cout << "TEST RESULTS: " << g_tests_passed << " PASSED, " << g_tests_failed << " FAILED.\n";
    std::cout << "=======================================================\n";

    return g_tests_failed == 0 ? 0 : 1;
}
