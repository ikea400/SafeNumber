#include <gtest/gtest.h>
#include "SafeNumber.h"

using namespace Ikea400;

TEST(SafeNumberTest, NegativeConstructorAllowed) {
    using SafeIntAllowNeg = SafeNumber<int, true>;
    ASSERT_NO_THROW({
        SafeIntAllowNeg num(-5);
	});
}

TEST(SafeNumberTest, NegativeConstructorDisallowed) {
    using SafeIntDisallowNeg = SafeNumber<int, false>;
    EXPECT_THROW({
        SafeIntDisallowNeg num(-5);
        }, SafeNumberUnallowedNegative);
}

TEST(SafeNumberTest, Assign) {
    using SafeInt = SafeNumber<int, false>;
    SafeInt num1(10);
    SafeInt num2(20);
    num1 = num2;
	ASSERT_EQ(num1.Get(), 20);
}

TEST(SafeNumberTest, AdditionNormal) {
    SafeNumber<int> a(10);
    SafeNumber<int> b(5);

    EXPECT_NO_THROW({
        auto result = a + b;
        EXPECT_EQ(*result, 15);
        });
}

TEST(SafeNumberTest, AdditionNegative) {
    SafeNumber<int> a(-7);
    SafeNumber<int> b(-3);

    EXPECT_NO_THROW({
        auto result = a + b;
        EXPECT_EQ(*result, -10);
        });
}

TEST(SafeNumberTest, AdditionCrossSigns) {
    SafeNumber<int> a(-5);
    SafeNumber<int> b(10);

    EXPECT_NO_THROW({
        auto result = a + b;
        EXPECT_EQ(*result, 5);
        });
}

TEST(SafeNumberTest, AdditionPositiveOverflow) {
    SafeNumber<int> a(std::numeric_limits<int>::max());
    SafeNumber<int> b(1);

    EXPECT_THROW(
        ([]() {
            SafeNumber<int> a(std::numeric_limits<int>::max());
            SafeNumber<int> b(1);
            auto result = a + b;
            }()),
        SafeNumberOverflow
    );
}

TEST(SafeNumberTest, AdditionNegativeOverflow) {
	using SafeInt = SafeNumber<int, true>;
    SafeInt a(std::numeric_limits<int>::min());
    SafeInt b(-1);

    EXPECT_THROW(
        ([]() {
            SafeInt a(std::numeric_limits<int>::min());
            SafeInt b(-1);
            auto result = a + b;
            }()),
        SafeNumberOverflow
    );
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
