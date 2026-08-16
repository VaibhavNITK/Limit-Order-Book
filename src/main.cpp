#include "OrderBook.hpp"
#include <iostream>
#include <iomanip>

using namespace lob;

void printTrades(const std::vector<Trade>& trades) {
    if (trades.empty()) {
        std::cout << "-> No trades executed.\n";
        return;
    }
    std::cout << "-> EXECUTED TRADES (" << trades.size() << "):\n";
    for (const auto& trade : trades) {
        std::cout << "   [Trade] Buy Order #" << trade.buyOrderId
                  << " matched with Sell Order #" << trade.sellOrderId
                  << " | Qty: " << trade.quantity
                  << " @ Price: $" << std::fixed << std::setprecision(2) << trade.price << "\n";
    }
}

int main() {
    std::cout << "=======================================================\n";
    std::cout << "       QUANT DEV: C++ LIMIT ORDER BOOK DEMO            \n";
    std::cout << "=======================================================\n\n";

    OrderBook book;

    std::cout << "1. Seeding initial Ask orders (Sellers)..." << std::endl;
    book.addOrder(Order(101, Side::SELL, OrderType::LIMIT, 100.50, 100));
    book.addOrder(Order(102, Side::SELL, OrderType::LIMIT, 100.60, 200));
    book.addOrder(Order(103, Side::SELL, OrderType::LIMIT, 100.50, 150)); // Same price, FIFO position 2
    book.printBook();

    std::cout << "2. Seeding initial Bid orders (Buyers)..." << std::endl;
    book.addOrder(Order(201, Side::BUY, OrderType::LIMIT, 100.20, 300));
    book.addOrder(Order(202, Side::BUY, OrderType::LIMIT, 100.10, 150));
    book.printBook();

    std::cout << "3. Submitting an aggressive Limit Buy Order #203 (Qty: 180 @ $100.50)..." << std::endl;
    std::cout << "   (Expected: Matches 100 shares from Order #101, and 80 shares from Order #103)\n";
    auto trades1 = book.addOrder(Order(203, Side::BUY, OrderType::LIMIT, 100.50, 180));
    printTrades(trades1);
    book.printBook();

    std::cout << "4. Submitting a Market Buy Order #204 (Qty: 250)..." << std::endl;
    std::cout << "   (Expected: Sweeps remaining 70 shares of #103 @ $100.50, and 180 shares of #102 @ $100.60)\n";
    auto trades2 = book.addOrder(Order(204, Side::BUY, OrderType::MARKET, 0.0, 250));
    printTrades(trades2);
    book.printBook();

    std::cout << "5. Cancelling Order #202 (Bid @ $100.10)..." << std::endl;
    bool cancelled = book.cancelOrder(202);
    std::cout << "-> Order #202 Cancelled: " << (cancelled ? "SUCCESS" : "FAILED") << "\n";
    book.printBook();

    std::cout << "Demo completed successfully!\n";
    return 0;
}
