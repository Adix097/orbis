#include <cstdint>
#include <vector>

#include <catch2/catch_test_macros.hpp>

#include <orbis/packet.hpp>

using Bytes = std::vector<std::uint8_t>;

TEST_CASE("Packet format constants match the wire layout", "[packet]") {
    REQUIRE(orbis::kPacketVersion == 1);
    REQUIRE(orbis::kPacketHeaderSize == 7);
    REQUIRE(orbis::kMaxPayloadSize == 65535);
}

TEST_CASE("A default Packet is empty and uses the current version", "[packet]") {
    const orbis::Packet p;

    REQUIRE(p.version == orbis::kPacketVersion);
    REQUIRE(p.source == orbis::NodeId{0});
    REQUIRE(p.destination == orbis::NodeId{0});
    REQUIRE(p.payload.empty());
}

TEST_CASE("Packet can be built with designated initializers", "[packet]") {
    // Fields must be named in declaration order
    const orbis::Packet p{
        .source = orbis::NodeId{1},
        .destination = orbis::NodeId{2},
        .payload = Bytes{0x48, 0x65, 0x6C, 0x6C, 0x6F},
    };

    REQUIRE(p.version == 1);
    REQUIRE(p.source.value() == 1);
    REQUIRE(p.destination.value() == 2);
    REQUIRE(p.payload.size() == 5);
}

TEST_CASE("Packet equality compares every field", "[packet]") {
    const orbis::Packet base{
        .source = orbis::NodeId{1},
        .destination = orbis::NodeId{2},
        .payload = Bytes{1, 2, 3},
    };

    REQUIRE(base == base);

    orbis::Packet other = base;
    REQUIRE(other == base);

    other.version = 2;
    REQUIRE(other != base);

    other = base;
    other.source = orbis::NodeId{9};
    REQUIRE(other != base);

    other = base;
    other.destination = orbis::NodeId{9};
    REQUIRE(other != base);

    other = base;
    other.payload.push_back(4);
    REQUIRE(other != base);
}