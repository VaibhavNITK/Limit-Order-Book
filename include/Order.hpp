#ifndef ORDER_HPP
#define ORDER_HPP

#include "Types.hpp"

namespace lob {

struct Order {
    OrderId id;
    Side side;
    OrderType type;
    TimeInForce tif;
    Price price;
    Quantity initialQuantity;
    Quantity remainingQuantity;
    Timestamp timestamp;

    Order(OrderId id, Side side, OrderType type, Price price, Quantity quantity, TimeInForce tif = TimeInForce::GTC, Timestamp timestamp = 0)
        : id(id), side(side), type(type), tif(tif), price(price),
          initialQuantity(quantity), remainingQuantity(quantity), timestamp(timestamp) {}

    bool isFilled() const {
        return remainingQuantity == 0;
    }

    void fill(Quantity qty) {
        if (qty > remainingQuantity) {
            remainingQuantity = 0;
        } else {
            remainingQuantity -= qty;
        }
    }
};

} // namespace lob

#endif // ORDER_HPP
