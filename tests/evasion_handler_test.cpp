#include <gmock/gmock.h>
#include <memory>
#include "defense/evasion_handler.hpp"

using namespace lab3;
using testing::_;
using testing::Ref;
using testing::StrictMock;

class MockDamageHandler : public DamageHandler {
public:
    MOCK_METHOD(void, handle, (Damage& damage), (override));
};

TEST(EvasionHandlerTest, EvadesAndStopsChain) {
    EvasionHandler handler(1.0);
    auto next = std::make_unique<StrictMock<MockDamageHandler>>();
    EXPECT_CALL(*next, handle(_)).Times(0);
    handler.setNext(std::move(next));
    Damage damage(40);

    handler.handle(damage);

    EXPECT_EQ(0, damage.getAmount());
    EXPECT_TRUE(damage.isEvaded());
}

TEST(EvasionHandlerTest, ForwardsDamageWhenRollFails) {
    EvasionHandler handler(0.0);
    auto next = std::make_unique<StrictMock<MockDamageHandler>>();
    Damage damage(40);
    EXPECT_CALL(*next, handle(Ref(damage))).Times(1);
    handler.setNext(std::move(next));

    handler.handle(damage);

    EXPECT_EQ(40, damage.getAmount());
    EXPECT_FALSE(damage.isEvaded());
}