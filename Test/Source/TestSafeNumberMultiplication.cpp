#include <gtest/gtest.h>
#include "SafeNumber.h"

using namespace Ikea400;

using SafeInt = SafeNumber<int, true>;
using SafeIntPositive = SafeNumber<int, false>;

// --------------------------------------------------
// 1. Basic Multiplication Cases
// --------------------------------------------------

TEST(SafeNumberTest, MultiplyTwoPositives) {
    SafeInt a(6);
    SafeInt b(7);
    auto result = a * b;
    EXPECT_EQ(result.Get(), 42);
}

TEST(SafeNumberTest, MultiplyPositiveAndNegative) {
    SafeInt a(5);
    SafeInt b(-3);
    auto result = a * b;
    EXPECT_EQ(result.Get(), -15);
}

TEST(SafeNumberTest, MultiplyTwoNegatives) {
    SafeInt a(-4);
    SafeInt b(-2);
    auto result = a * b;
    EXPECT_EQ(result.Get(), 8);
}

TEST(SafeNumberTest, MultiplyWithZeroLeft) {
    SafeInt a(0);
    SafeInt b(1234);
    auto result = a * b;
    EXPECT_EQ(result.Get(), 0);
}

TEST(SafeNumberTest, MultiplyWithZeroRight) {
    SafeInt a(9999);
    SafeInt b(0);
    auto result = a * b;
    EXPECT_EQ(result.Get(), 0);
}

// --------------------------------------------------
// 2. Positive Overflow and Edge Boundaries
// --------------------------------------------------

TEST(SafeNumberTest, MultiplyMaxByOne_NoOverflow) {
    SafeInt a(std::numeric_limits<int>::max());
    SafeInt b(1);
    EXPECT_NO_THROW({
        auto result = a * b;
        EXPECT_EQ(result.Get(), std::numeric_limits<int>::max());
        });
}

TEST(SafeNumberTest, MultiplyMaxByTwo_Overflow) {
    EXPECT_THROW(
        ([]() {
            SafeInt a(std::numeric_limits<int>::max());
            SafeInt b(2);
            auto result = a * b;
            (void)result;
            }()),
        SafeNumberOverflow
    );
}

TEST(SafeNumberTest, MultiplyHalfMaxByTwo_NoOverflow) {
    SafeInt a(std::numeric_limits<int>::max() / 2);
    SafeInt b(2);
    EXPECT_NO_THROW({
        auto result = a * b;
        EXPECT_EQ(result.Get(), (std::numeric_limits<int>::max() / 2) * 2);
        });
}

// --------------------------------------------------
// 3. Negative Overflow and Underflow Boundaries
// --------------------------------------------------

TEST(SafeNumberTest, MultiplyMinByOne_NoOverflow) {
    SafeInt a(std::numeric_limits<int>::min());
    SafeInt b(1);
    EXPECT_NO_THROW({
        auto result = a * b;
        EXPECT_EQ(result.Get(), std::numeric_limits<int>::min());
        });
}

TEST(SafeNumberTest, MultiplyMinByMinusOne_Overflow) {
    EXPECT_THROW(
        ([]() {
            // INT_MIN * -1 cannot fit in signed int
            SafeInt a(std::numeric_limits<int>::min());
            SafeInt b(-1);
            auto result = a * b;
            (void)result;
            }()),
        SafeNumberOverflow
    );
}

TEST(SafeNumberTest, MultiplyLargeNegatives_Overflow) {
    EXPECT_THROW(
        ([]() {
            SafeInt a(std::numeric_limits<int>::min() / 2);
            SafeInt b(3);
            auto result = a * b;
            (void)result;
            }()),
        SafeNumberOverflow
    );
}

TEST(SafeNumberTest, MultiplyNearUnderflow_NoOverflow) {
    SafeInt a(std::numeric_limits<int>::min() / 2);
    SafeInt b(1);
    EXPECT_NO_THROW({
        auto result = a * b;
        EXPECT_EQ(result.Get(), std::numeric_limits<int>::min() / 2);
        });
}

// --------------------------------------------------
// 4. Disallow Negative Behavior (ALLOW_NEGATIVE = false)
// --------------------------------------------------

TEST(SafeNumberTest, MultiplyDisallowNegativeResult) {
    EXPECT_THROW(
        ([]() {
            SafeIntPositive a(5);
            SafeIntPositive b(-2);
            auto result = a * b;
            (void)result;
            }()),
        SafeNumberUnallowedNegative
    );
}

TEST(SafeNumberTest, MultiplyDisallowNegativeInput) {
    EXPECT_THROW(
        ([]() {
            SafeIntPositive a(-5);
            SafeIntPositive b(3);
            auto result = a * b;
            (void)result;
            }()),
        SafeNumberUnallowedNegative
    );
}

TEST(SafeNumberTest, MultiplyDisallowNegativeValidPositiveResult) {
    SafeIntPositive a(4);
    SafeIntPositive b(3);
    EXPECT_NO_THROW({
        auto result = a * b;
        EXPECT_EQ(result.Get(), 12);
        });
}

// --------------------------------------------------
// 5. Unsigned Tests
// --------------------------------------------------

TEST(SafeNumberTest, MultiplyUnsignedNormal) {
    SafeNumber<unsigned int> a(10);
    SafeNumber<unsigned int> b(20);
    auto result = a * b;
    EXPECT_EQ(result.Get(), 200u);
}

TEST(SafeNumberTest, MultiplyUnsignedOverflow) {
    EXPECT_THROW(
        ([]() {
            SafeNumber<unsigned int> a(std::numeric_limits<unsigned int>::max());
            SafeNumber<unsigned int> b(2);
            auto result = a * b;
            (void)result;
            }()),
        SafeNumberOverflow
    );
}

TEST(SafeNumberTest, MultiplyUnsignedMaxByOne_NoOverflow) {
    SafeNumber<unsigned int> a(std::numeric_limits<unsigned int>::max());
    SafeNumber<unsigned int> b(1);
    EXPECT_NO_THROW({
        auto result = a * b;
        EXPECT_EQ(result.Get(), std::numeric_limits<unsigned int>::max());
        });
}

// --------------------------------------------------
// 6. Self Multiplication and Chained Operations
// --------------------------------------------------

TEST(SafeNumberTest, MultiplySelf) {
    SafeInt a(5);
    a = a * a;
    EXPECT_EQ(a.Get(), 25);
}

TEST(SafeNumberTest, MultiplyChainThreeNumbers) {
    SafeInt a(2);
    SafeInt b(3);
    SafeInt c(4);
    auto result = a * b * c;
    EXPECT_EQ(result.Get(), 24);
}
