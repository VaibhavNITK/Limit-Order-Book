#ifndef TYPES_HPP
#define TYPES_HPP

#include <cstdint>
#include <iostream>
#include <string>

namespace lob {

using OrderId = uint64_t;
using Price = double;
using Quantity = uint32_t;
using Timestamp = uint64_t; // Nanoseconds or milliseconds timestamp

enum class Side {
    BUY,
    SELL
};

enum class OrderType {
    LIMIT,
    MARKET
};

enum class TimeInForce {
    GTC, // Good 'Til Cancelled
    IOC  // Immediate-or-Cancel
};

inline std::string SideToString(Side side) {
    return side == Side::BUY ? "BUY" : "SELL";
}

inline std::string OrderTypeToString(OrderType type) {
    return type == OrderType::LIMIT ? "LIMIT" : "MARKET";
}

inline std::string TIFToString(TimeInForce tif) {
    return tif == TimeInForce::GTC ? "GTC" : "IOC";
}

} // namespace lob

#endif // TYPES_HPP
