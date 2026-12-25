#include <cstdint>
#include <vector>

#include <catch2/catch_test_macros.hpp>

#include <orbis/packet_codec.hpp>

using Bytes = std::vector<std::uint8_t>;

const Bytes kHello{
    0x01, 0x00, 0x01, 0x00, 0x02, 0x00, 0x05, 0x48, 0x65, 0x6C, 0x6C, 0x6F
};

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

TEST_CASE("encode rejects an unknown version", "[codec]") {
    const orbis::Packet packet{.version = 2};

    const auto result = orbis::encode(packet);

    REQUIRE_FALSE(result.ok());
    REQUIRE(result.error() == orbis::Error::UnsupportedVersion);
}

TEST_CASE("encode enforces the payload limit", "[codec]") {
    orbis::Packet packet;

    // the largest payload still fits
    packet.payload.resize(orbis::kMaxPayloadSize);
    REQUIRE(orbis::encode(packet).ok());

    // one more byte does not
    packet.payload.push_back(0);
    const auto result = orbis::encode(packet);

    REQUIRE_FALSE(result.ok());
    REQUIRE(result.error() == orbis::Error::PayloadTooLarge);
}

TEST_CASE("decode recovers every field", "[codec]") {
    const auto result = orbis::decode(kHello);

    REQUIRE(result.ok());
    REQUIRE(result.value().version == 1);
    REQUIRE(result.value().source == orbis::NodeId{1});
    REQUIRE(result.value().destination == orbis::NodeId{2});
    REQUIRE(result.value().payload == Bytes{'H', 'e', 'l', 'l', 'o'});
}

TEST_CASE("decode rejects every truncated input", "[codec]") {
    for (std::size_t n = 0; n < kHello.size(); ++n) {
        const auto result = orbis::decode(std::span(kHello).first(n));

        REQUIRE_FALSE(result.ok());
        REQUIRE(result.error() == orbis::Error::UnexpectedEnd);
    }
}

TEST_CASE("decode rejects an unknown version", "[codec]") {
    Bytes wire = kHello;
    wire[0] = 2;

    const auto result = orbis::decode(wire);

    REQUIRE_FALSE(result.ok());
    REQUIRE(result.error() == orbis::Error::UnsupportedVersion);
}

TEST_CASE("decode rejects trailing bytes", "[codec]") {
    Bytes wire = kHello;
    wire.push_back(0);

    const auto result = orbis::decode(wire);

    REQUIRE_FALSE(result.ok());
    REQUIRE(result.error() == orbis::Error::TrailingBytes);
}