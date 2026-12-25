#pragma once

#include <cstdint>
#include <vector>
#include <span>

#include <orbis/packet.hpp>
#include <orbis/result.hpp>

namespace orbis {

    // turns a packet into its wire bytes
    Result<std::vector<std::uint8_t>> encode(const Packet& packet);

    // turns wire bytes back into a packet
    // the input must hold exactly one packet
    Result<Packet> decode(std::span<const std::uint8_t> input);

}  // namespace orbis
