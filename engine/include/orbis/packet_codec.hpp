#pragma once

#include <cstdint>
#include <vector>

#include <orbis/packet.hpp>
#include <orbis/result.hpp>

namespace orbis {

    // turns a packet into its wire bytes
    Result<std::vector<std::uint8_t>> encode(const Packet& packet);

}  // namespace orbis
