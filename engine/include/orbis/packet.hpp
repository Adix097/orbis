#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

#include <orbis/node_id.hpp>

namespace orbis {

    // packet format
    //
    // version             1 byte
    // source              2 bytes
    // destination         2 bytes
    // payload length      2 bytes
    // payload             variable
    //
    // The payload length is not stored in Packet: it is always payload.size()

    inline constexpr std::uint8_t kPacketVersion = 1;
    inline constexpr std::size_t kPacketHeaderSize = 1 + 2 + 2 + 2;
    inline constexpr std::size_t kMaxPayloadSize = std::numeric_limits<std::uint16_t>::max();

    struct Packet {
        std::uint8_t version = kPacketVersion;
        NodeId source{0};
        NodeId destination{0};
        std::vector<std::uint8_t> payload{};

        bool operator==(const Packet&) const = default;
    };

}  // namespace orbis