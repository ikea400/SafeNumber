#include <gtest/gtest.h>
#include "SafeNumber.h"

TEST(SafeNumberTest, NegativeConstructorAllowed) {
    using SafeIntAllowNeg = Ikea400::SafeNumber<int, true>;
    ASSERT_NO_THROW({
        SafeIntAllowNeg num(-5);
	});
}

TEST(SafeNumberTest, NegativeConstructorDisallowed) {
    using SafeIntDisallowNeg = Ikea400::SafeNumber<int, false>;
    EXPECT_THROW({
        SafeIntDisallowNeg num(-5);
        }, Ikea400::SafeNumberUnallowedNegative);
}

TEST(SafeNumberTest, Assign) {
    using SafeInt = Ikea400::SafeNumber<int, false>;
    SafeInt num1(10);
    SafeInt num2(20);
    num1 = num2;
	ASSERT_EQ(num1.Get(), 20);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
