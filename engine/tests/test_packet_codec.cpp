#include <cstdint>
#include <vector>

#include <catch2/catch_test_macros.hpp>

#include <orbis/packet_codec.hpp>

using Bytes = std::vector<std::uint8_t>;

TEST_CASE("encode produces the exact wire bytes", "[codec]") {
    const orbis::Packet packet{
        .source = orbis::NodeId{1},
        .destination = orbis::NodeId{2},
        .payload = Bytes{'H', 'e', 'l', 'l', 'o'},
    };

    const auto result = orbis::encode(packet);

    REQUIRE(result.ok());
    REQUIRE(
        result.value() == Bytes{
            0x01, 0x00, 0x01, 0x00, 0x02, 0x00, 0x05,
            0x48, 0x65, 0x6C, 0x6C, 0x6F
        }
    );
}