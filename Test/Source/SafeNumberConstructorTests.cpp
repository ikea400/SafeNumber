#include <gtest/gtest.h>
#include "SafeNumber.h"

using namespace Ikea400;

TEST(SafeNumberConstructor, ConstructFromSmallerUnsignedToLargerSigned) {
    SafeNumber<int32_t> sn(123u);
    EXPECT_EQ(sn.Get(), 123);
}

TEST(SafeNumberConstructor, ConstructFromLargerUnsignedToSmallerSigned_Overflow) {
    EXPECT_THROW((SafeNumber<int8_t>(static_cast<uint32_t>(std::numeric_limits<uint32_t>::max()))), SafeNumberOverflow);
}

TEST(SafeNumberConstructor, ConstructFromSmallerSignedToLargerUnsigned) {
    SafeNumber<uint32_t> sn(42);
    EXPECT_EQ(sn.Get(), 42u);
}

TEST(SafeNumberConstructor, ConstructFromNegativeSignedToSignedWithAllowNegativeTrue) {
    SafeNumber<int32_t, true> sn(-123);
    EXPECT_EQ(sn.Get(), -123);
}

TEST(SafeNumberConstructor, ConstructFromNegativeSignedToSignedWithAllowNegativeFalse) {
    EXPECT_THROW((SafeNumber<int32_t, false>(-123)), SafeNumberUnallowedNegative);
}

TEST(SafeNumberConstructor, ConstructFromSignedToSigned_Overflow) {
    EXPECT_THROW((SafeNumber<int8_t>(static_cast<int64_t>(std::numeric_limits<int64_t>::min()))), SafeNumberOverflow);
}

TEST(SafeNumberConstructor, ConstructFromUnsignedToUnsigned_NoOverflow) {
    SafeNumber<uint32_t> sn(123u);
    EXPECT_EQ(sn.Get(), 123u);
}

TEST(SafeNumberConstructor, ConstructFromUnsignedToUnsigned_Overflow) {
    EXPECT_THROW((SafeNumber<uint8_t>(static_cast<uint32_t>(std::numeric_limits<uint32_t>::max()))), SafeNumberOverflow);
}

TEST(SafeNumberConstructor, ConstructFromSignedToSigned_NoOverflow) {
    SafeNumber<int32_t> sn(-42);
    EXPECT_EQ(sn.Get(), -42);
}

TEST(SafeNumberConstructor, ConstructFromSignedToSigned_OverflowMax) {
    EXPECT_THROW((SafeNumber<int8_t>(static_cast<int32_t>(std::numeric_limits<int32_t>::max()))), SafeNumberOverflow);
}

TEST(SafeNumberConstructor, ConstructFromSignedToSigned_OverflowMin) {
    EXPECT_THROW((SafeNumber<int8_t>(static_cast<int32_t>(std::numeric_limits<int32_t>::min()))), SafeNumberOverflow);
}

TEST(SafeNumberConstructor, ConstructFromZero) {
    SafeNumber<int32_t> sn(0);
    EXPECT_EQ(sn.Get(), 0);
    SafeNumber<uint32_t> snu(0u);
    EXPECT_EQ(snu.Get(), 0u);
}