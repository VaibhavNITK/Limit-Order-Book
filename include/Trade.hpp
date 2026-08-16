#ifndef TRADE_HPP
#define TRADE_HPP

#include "Types.hpp"

namespace lob {

struct Trade {
    OrderId buyOrderId;
    OrderId sellOrderId;
    Price price;
    Quantity quantity;
    Timestamp timestamp;

    Trade(OrderId buyId, OrderId sellId, Price price, Quantity quantity, Timestamp timestamp = 0)
        : buyOrderId(buyId), sellOrderId(sellId), price(price), quantity(quantity), timestamp(timestamp) {}
};

} // namespace lob

#endif // TRADE_HPP
