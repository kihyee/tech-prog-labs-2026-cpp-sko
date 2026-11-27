#include <gtest/gtest.h>
#include <algorithm>
#include <string>
#include <vector>
#include "core/dice.hpp"

using namespace lab3;

class DiceTest : public testing::Test {
protected:
    void SetUp() override { Dice::getInstance().reseed(2026); }
};

TEST_F(DiceTest, ReturnsSameInstance) {
    EXPECT_EQ(&Dice::getInstance(), &Dice::getInstance());
}

TEST_F(DiceTest, RollsStayWithinBounds) {
    const int min = 1, max = 6;
    for (int i = 0; i < 100; ++i) {
        int result = Dice::getInstance().roll(min, max);
        EXPECT_GE(result, min);
        EXPECT_LE(result, max);
    }
}

TEST_F(DiceTest, EqualBoundsReturnOnlyValue) {
    const int value = 7;
    EXPECT_EQ(Dice::getInstance().roll(value, value), value);
}

TEST_F(DiceTest, HandlesCertainOutcomes) {
    const double impossible = 0, certain = 1;
    for (int i = 0; i < 100; ++i) {
        EXPECT_FALSE(Dice::getInstance().chance(impossible));
        EXPECT_TRUE(Dice::getInstance().chance(certain));
    }
}

TEST_F(DiceTest, PicksOnlyElement) {
    const std::vector<std::string> options{"меч"};
    EXPECT_EQ(&Dice::getInstance().pick(options), &options.front());
}

TEST_F(DiceTest, PicksElementFromList) {
    const std::vector<std::string> options{"меч", "щит", "посох"};
    for (int i = 0; i < 100; ++i) {
        const auto& result = Dice::getInstance().pick(options);
        EXPECT_NE(std::find(options.begin(), options.end(), result), options.end());
    }
}

TEST_F(DiceTest, ReseedRepeatsSequence) {
    const unsigned seed = 42;
    const int count = 10;
    std::vector<int> first, repeated;
    Dice::getInstance().reseed(seed);
    for (int i = 0; i < count; ++i) first.push_back(Dice::getInstance().roll(1, 100));
    Dice::getInstance().reseed(seed);
    for (int i = 0; i < count; ++i) repeated.push_back(Dice::getInstance().roll(1, 100));
    EXPECT_EQ(first, repeated);
}