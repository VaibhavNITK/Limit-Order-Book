#ifndef PRICE_LEVEL_HPP
#define PRICE_LEVEL_HPP

#include "Order.hpp"
#include <list>

namespace lob {

class PriceLevel {
private:
    Price price_;
    Quantity totalVolume_;
    std::list<Order> orders_;

public:
    PriceLevel() : price_(0.0), totalVolume_(0) {}
    explicit PriceLevel(Price price) : price_(price), totalVolume_(0) {}

    Price getPrice() const { return price_; }
    Quantity getTotalVolume() const { return totalVolume_; }
    size_t getOrderCount() const { return orders_.size(); }
    bool isEmpty() const { return orders_.empty(); }

    const std::list<Order>& getOrders() const { return orders_; }
    std::list<Order>& getOrders() { return orders_; }

    using OrderIterator = std::list<Order>::iterator;

    OrderIterator addOrder(const Order& order) {
        orders_.push_back(order);
        totalVolume_ += order.remainingQuantity;
        return std::prev(orders_.end());
    }

    void removeOrder(OrderIterator it) {
        totalVolume_ -= it->remainingQuantity;
        orders_.erase(it);
    }

    void decreaseVolume(Quantity qty) {
        totalVolume_ -= qty;
    }
};

} // namespace lob

#endif // PRICE_LEVEL_HPP
