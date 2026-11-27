#include <gtest/gtest.h>
#include "defense/barrier_handler.hpp"

using namespace lab3;

struct DamageCase { int incoming, absorbed, remaining; };
class BarrierBoundaryTest : public testing::TestWithParam<DamageCase> {};

TEST_P(BarrierBoundaryTest, HandlesDamageBoundaries) {
    const auto data = GetParam();
    // Arrange
    BarrierHandler barrier(30);
    Damage damage(data.incoming);
    // Act
    barrier.handle(damage);
    // Assert
    EXPECT_EQ(data.absorbed, damage.getAbsorbed());
    EXPECT_EQ(data.remaining, damage.getAmount());
}

INSTANTIATE_TEST_SUITE_P(Boundaries, BarrierBoundaryTest, testing::Values(
    DamageCase{0, 0, 0}, DamageCase{10, 10, 0},
    DamageCase{30, 30, 0}, DamageCase{40, 30, 10}
));

TEST(BarrierHandlerTest, SpendsCapacityAcrossHits) {
    BarrierHandler barrier(30);
    Damage first(20), second(20), third(20);
    barrier.handle(first);
    barrier.handle(second);
    barrier.handle(third);
    EXPECT_EQ(20, first.getAbsorbed());
    EXPECT_EQ(0, first.getAmount());
    EXPECT_EQ(10, second.getAbsorbed());
    EXPECT_EQ(10, second.getAmount());
    EXPECT_EQ(0, third.getAbsorbed());
    EXPECT_EQ(20, third.getAmount());
}