#include "OrderBook.hpp"
#include <iostream>
#include <iomanip>
#include <algorithm>

namespace lob {

std::vector<Trade> OrderBook::addOrder(Order order) {
    if (orderMap_.find(order.id) != orderMap_.end()) {
        std::cerr << "[Error] Order ID " << order.id << " already exists!\n";
        return {};
    }

    if (order.side == Side::BUY) {
        return matchBuyOrder(order);
    } else {
        return matchSellOrder(order);
    }
}

std::vector<Trade> OrderBook::matchBuyOrder(Order order) {
    std::vector<Trade> trades;

    // Match against Asks (lowest ask first)
    while (order.remainingQuantity > 0 && !asks_.empty()) {
        auto bestAskIt = asks_.begin();
        Price bestAskPrice = bestAskIt->first;
        PriceLevel& level = bestAskIt->second;

        // For LIMIT order, check if buy price is at or above lowest ask
        if (order.type == OrderType::LIMIT && order.price < bestAskPrice) {
            break; // Cannot cross book further
        }

        // Match with resting orders in FIFO order at this price level
        auto& ordersList = level.getOrders();
        auto restingIt = ordersList.begin();

        while (restingIt != ordersList.end() && order.remainingQuantity > 0) {
            Order& restingOrder = *restingIt;
            Quantity tradeQty = std::min(order.remainingQuantity, restingOrder.remainingQuantity);

            // Create trade record (buyOrderId, sellOrderId, executionPrice, quantity)
            trades.emplace_back(order.id, restingOrder.id, bestAskPrice, tradeQty);

            // Update remaining quantities
            order.fill(tradeQty);
            restingOrder.fill(tradeQty);
            level.decreaseVolume(tradeQty);

            if (restingOrder.isFilled()) {
                orderMap_.erase(restingOrder.id);
                restingIt = ordersList.erase(restingIt);
            } else {
                ++restingIt;
            }
        }

        // If price level is now empty, remove it from asks map
        if (level.isEmpty()) {
            asks_.erase(bestAskIt);
        }
    }

    // Handle remaining un-filled quantity
    if (order.remainingQuantity > 0) {
        if (order.type == OrderType::LIMIT && order.tif == TimeInForce::GTC) {
            // Add remaining limit order to Bids
            auto [levelIt, inserted] = bids_.try_emplace(order.price, PriceLevel(order.price));
            auto orderIt = levelIt->second.addOrder(order);
            orderMap_[order.id] = OrderEntry{order.price, Side::BUY, orderIt};
        }
        // IOC or MARKET orders drop any unexecuted remaining quantity
    }

    return trades;
}

std::vector<Trade> OrderBook::matchSellOrder(Order order) {
    std::vector<Trade> trades;

    // Match against Bids (highest bid first)
    while (order.remainingQuantity > 0 && !bids_.empty()) {
        auto bestBidIt = bids_.begin();
        Price bestBidPrice = bestBidIt->first;
        PriceLevel& level = bestBidIt->second;

        // For LIMIT order, check if sell price is at or below highest bid
        if (order.type == OrderType::LIMIT && order.price > bestBidPrice) {
            break; // Cannot cross book further
        }

        // Match with resting orders in FIFO order at this price level
        auto& ordersList = level.getOrders();
        auto restingIt = ordersList.begin();

        while (restingIt != ordersList.end() && order.remainingQuantity > 0) {
            Order& restingOrder = *restingIt;
            Quantity tradeQty = std::min(order.remainingQuantity, restingOrder.remainingQuantity);

            // Create trade record (buyOrderId, sellOrderId, executionPrice, quantity)
            trades.emplace_back(restingOrder.id, order.id, bestBidPrice, tradeQty);

            // Update remaining quantities
            order.fill(tradeQty);
            restingOrder.fill(tradeQty);
            level.decreaseVolume(tradeQty);

            if (restingOrder.isFilled()) {
                orderMap_.erase(restingOrder.id);
                restingIt = ordersList.erase(restingIt);
            } else {
                ++restingIt;
            }
        }

        // If price level is now empty, remove it from bids map
        if (level.isEmpty()) {
            bids_.erase(bestBidIt);
        }
    }

    // Handle remaining un-filled quantity
    if (order.remainingQuantity > 0) {
        if (order.type == OrderType::LIMIT && order.tif == TimeInForce::GTC) {
            // Add remaining limit order to Asks
            auto [levelIt, inserted] = asks_.try_emplace(order.price, PriceLevel(order.price));
            auto orderIt = levelIt->second.addOrder(order);
            orderMap_[order.id] = OrderEntry{order.price, Side::SELL, orderIt};
        }
        // IOC or MARKET orders drop any unexecuted remaining quantity
    }

    return trades;
}

bool OrderBook::cancelOrder(OrderId orderId) {
    auto it = orderMap_.find(orderId);
    if (it == orderMap_.end()) {
        return false;
    }

    const OrderEntry& entry = it->second;
    if (entry.side == Side::BUY) {
        auto levelIt = bids_.find(entry.price);
        if (levelIt != bids_.end()) {
            levelIt->second.removeOrder(entry.iterator);
            if (levelIt->second.isEmpty()) {
                bids_.erase(levelIt);
            }
        }
    } else {
        auto levelIt = asks_.find(entry.price);
        if (levelIt != asks_.end()) {
            levelIt->second.removeOrder(entry.iterator);
            if (levelIt->second.isEmpty()) {
                asks_.erase(levelIt);
            }
        }
    }

    orderMap_.erase(it);
    return true;
}

bool OrderBook::modifyQuantity(OrderId orderId, Quantity newQuantity) {
    auto it = orderMap_.find(orderId);
    if (it == orderMap_.end()) {
        return false;
    }

    // If new quantity is 0, cancel order
    if (newQuantity == 0) {
        return cancelOrder(orderId);
    }

    OrderEntry& entry = it->second;
    Order& order = *(entry.iterator);

    // Dynamic adjustment of remaining quantity
    if (newQuantity < order.remainingQuantity) {
        // Reducing quantity preserves priority position in queue
        Quantity diff = order.remainingQuantity - newQuantity;
        order.remainingQuantity = newQuantity;
        if (entry.side == Side::BUY) {
            bids_[entry.price].decreaseVolume(diff);
        } else {
            asks_[entry.price].decreaseVolume(diff);
        }
    } else if (newQuantity > order.remainingQuantity) {
        // Increasing quantity loses priority: cancel & re-insert at tail
        Order newOrder = order;
        newOrder.remainingQuantity = newQuantity;
        newOrder.initialQuantity = newQuantity;
        cancelOrder(orderId);
        addOrder(newOrder);
    }

    return true;
}

std::optional<Price> OrderBook::getBestBid() const {
    if (bids_.empty()) return std::nullopt;
    return bids_.begin()->first;
}

std::optional<Price> OrderBook::getBestAsk() const {
    if (asks_.empty()) return std::nullopt;
    return asks_.begin()->first;
}

std::optional<Price> OrderBook::getSpread() const {
    auto bestBid = getBestBid();
    auto bestAsk = getBestAsk();
    if (bestBid && bestAsk) {
        return *bestAsk - *bestBid;
    }
    return std::nullopt;
}

Quantity OrderBook::getVolumeAtPrice(Side side, Price price) const {
    if (side == Side::BUY) {
        auto it = bids_.find(price);
        return it != bids_.end() ? it->second.getTotalVolume() : 0;
    } else {
        auto it = asks_.find(price);
        return it != asks_.end() ? it->second.getTotalVolume() : 0;
    }
}

void OrderBook::printBook(size_t depth) const {
    std::cout << "\n============================== LIMIT ORDER BOOK ==============================\n";
    std::cout << std::setw(12) << "BID QTY" << " | "
              << std::setw(12) << "BID PRICE" << " || "
              << std::setw(12) << "ASK PRICE" << " | "
              << std::setw(12) << "ASK QTY" << "\n";
    std::cout << "------------------------------------------------------------------------------\n";

    std::vector<std::pair<Price, Quantity>> bidLevels;
    for (auto it = bids_.begin(); it != bids_.end() && bidLevels.size() < depth; ++it) {
        bidLevels.emplace_back(it->first, it->second.getTotalVolume());
    }

    std::vector<std::pair<Price, Quantity>> askLevels;
    for (auto it = asks_.begin(); it != asks_.end() && askLevels.size() < depth; ++it) {
        askLevels.emplace_back(it->first, it->second.getTotalVolume());
    }

    size_t rows = std::max(bidLevels.size(), askLevels.size());
    for (size_t i = 0; i < rows; ++i) {
        if (i < bidLevels.size()) {
            std::cout << std::setw(12) << bidLevels[i].second << " | "
                      << std::setw(12) << std::fixed << std::setprecision(2) << bidLevels[i].first;
        } else {
            std::cout << std::setw(12) << "" << " | " << std::setw(12) << "";
        }

        std::cout << " || ";

        if (i < askLevels.size()) {
            std::cout << std::setw(12) << std::fixed << std::setprecision(2) << askLevels[i].first << " | "
                      << std::setw(12) << askLevels[i].second;
        } else {
            std::cout << std::setw(12) << "" << " | " << std::setw(12) << "";
        }
        std::cout << "\n";
    }

    std::cout << "------------------------------------------------------------------------------\n";
    auto bid = getBestBid();
    auto ask = getBestAsk();
    auto spread = getSpread();

    std::cout << "Best Bid: " << (bid ? std::to_string(*bid) : "N/A")
              << " | Best Ask: " << (ask ? std::to_string(*ask) : "N/A")
              << " | Spread: " << (spread ? std::to_string(*spread) : "N/A") << "\n";
    std::cout << "==============================================================================\n\n";
}

} // namespace lob
