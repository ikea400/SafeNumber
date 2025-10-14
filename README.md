# 🧮 SafeNumber

A C++20 header-only library that provides a **safe numeric wrapper** to prevent overflow, underflow, and invalid conversions — with optional restrictions for negative values.

---

## 🚀 Features
- ✅ Automatic **overflow / underflow detection**
- 🔄 **Safe conversions** between signed and unsigned types
- 🚫 Optional **negative value restriction**
- ⚙️ **Header-only**, lightweight, no dependencies
- 🧪 **GoogleTest** support for unit testing

---

## 💡 Example Usage

```cpp
#include "SafeNumber.h"

using SafeInt = Ikea400::SafeNumber<int>;
using SafeUInt = Ikea400::SafeNumber<unsigned int, 0, 1000'000'000>;

int main() {
    SafeInt a = 100;
    SafeInt b = 50;

    auto c = a + b;   // OK
    auto d = a * b;   // Checked for overflow
    auto e = a - b;   // Checked for underflow
    auto f = a / b;   // Checked for division by zero

    a += b;           // Safe compound addition
    a *= b;           // Safe compound multiplication

    try {
        SafeUInt x = -5; // Throws SafeNumberUnallowedNegative
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
    }
}


