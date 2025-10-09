#include <gtest/gtest.h>
#include "SafeNumber.h"

using namespace Ikea400;

TEST(SafeNumberOperatorMinus, Signed_NoOverflow)
{
    SafeNumber<int32_t> a(10);
    SafeNumber<int32_t> b(5);
    EXPECT_EQ(*(a - b), 5);

    SafeNumber<int32_t> c(-10);
    SafeNumber<int32_t> d(-5);
    EXPECT_EQ(*(c - d), -5);

    SafeNumber<int32_t> e(0);
    SafeNumber<int32_t> f(0);
    EXPECT_EQ(*(e - f), 0);
}

TEST(SafeNumberOperatorMinus, Signed_PositiveOverflow)
{
    SafeNumber<int32_t> a(std::numeric_limits<int32_t>::max());
    SafeNumber<int32_t> b(-1);
    EXPECT_THROW(a - b, SafeNumberOverflow);
}

TEST(SafeNumberOperatorMinus, Signed_NegativeOverflow)
{
    SafeNumber<int32_t> a(std::numeric_limits<int32_t>::min());
    SafeNumber<int32_t> b(1);
    EXPECT_THROW(a - b, SafeNumberOverflow);
}

TEST(SafeNumberOperatorMinus, Unsigned_NoUnderflow)
{
    SafeNumber<uint32_t> a(10);
    SafeNumber<uint32_t> b(5);
    EXPECT_EQ(*(a - b), 5);

    SafeNumber<uint32_t> c(0);
    SafeNumber<uint32_t> d(0);
    EXPECT_EQ(*(c - d), 0);
}

TEST(SafeNumberOperatorMinus, Unsigned_Underflow)
{
    SafeNumber<uint32_t> a(5);
    SafeNumber<uint32_t> b(10);
    EXPECT_THROW(a - b, SafeNumberOverflow);
}

TEST(SafeNumberOperatorMinus, NoNegativeAllowed_Throws)
{
    SafeNumber<uint32_t, false> a(10);
    SafeNumber<uint32_t, false> b(5);
    EXPECT_EQ(*(a - b), 5);

    SafeNumber<uint32_t, false> c(5);
    SafeNumber<uint32_t, false> d(10);
    EXPECT_THROW(c - d, SafeNumberOverflow);
}