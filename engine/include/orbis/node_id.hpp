#pragma once

#include <cstdint>

namespace orbis {

    // A distinct type, so a
    // node ID cannot be confused with a length or any other 16-bit number.
    class NodeId {
        public:
            constexpr explicit NodeId(std::uint16_t value) noexcept : value_(value) {}
            constexpr std::uint16_t value() const noexcept { return value_; }
            constexpr auto operator<=>(const NodeId&) const noexcept = default;
        
        private:
            std::uint16_t value_;
    };

}  // namespace orbis