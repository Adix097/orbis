#include <cstdint>
#include <type_traits>

#include <catch2/catch_test_macros.hpp>

#include <orbis/node_id.hpp>

// Compile-time guarantees: no accidental conversions in either direction
static_assert(!std::is_convertible_v<std::uint16_t, orbis::NodeId>);
static_assert(!std::is_convertible_v<orbis::NodeId, std::uint16_t>);
static_assert(!std::is_default_constructible_v<orbis::NodeId>);
static_assert(sizeof(orbis::NodeId) == sizeof(std::uint16_t));

TEST_CASE("NodeId stores and returns its value", "[node_id]") {
    REQUIRE(orbis::NodeId{0}.value() == 0);
    REQUIRE(orbis::NodeId{1}.value() == 1);
    REQUIRE(orbis::NodeId{0xFFFF}.value() == 0xFFFF);
}

TEST_CASE("NodeId compares by value", "[node_id]") {
    REQUIRE(orbis::NodeId{7} == orbis::NodeId{7});
    REQUIRE(orbis::NodeId{7} != orbis::NodeId{8});
    REQUIRE(orbis::NodeId{7} < orbis::NodeId{8});
    REQUIRE(orbis::NodeId{9} > orbis::NodeId{8});
}