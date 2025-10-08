
#include <iostream>

int* SafeAddInt(int* a, int b)
{
    if (!a) return nullptr;

    if ((b > 0 && *a > INT_MAX - b) ||
        (b < 0 && *a < INT_MIN - b)) {
        return nullptr;
    }

    *a += b;
    return a;
}

int* SafeSub(int* a, int b) 
{
    return SafeAddInt(a, -b);
}

#include <limits.h>

int* SafeMultiply(int* a, int b) {
    if (!a) return NULL;

    int x = *a;

    // Handle 0 early — multiplication with 0 is always safe
    if (x == 0 || b == 0) {
        *a = 0;
        return a;
    }

    // Check for overflow/underflow using safe limits
    if ((x == -1 && b == INT_MIN) || (b == -1 && x == INT_MIN)) {
        return NULL; // Special case: INT_MIN * -1 overflows
    }

    if (x > 0) {
        if (b > 0 && x > INT_MAX / b) return NULL;
        if (b < 0 && b < INT_MIN / x) return NULL;
    }
    else {
        if (b > 0 && x < INT_MIN / b) return NULL;
        if (b < 0 && x < INT_MAX / b) return NULL;
    }

    *a *= b;
    return a;
}


int main()
{
	std::cout << "SafeNumber\n";

    int value = INT_MIN + 8;
    int* result = SafeAddInt(&value, -10);
    if (!result) std::cout << "Overflow\n";
    else
        std::cout << *result << "\n";
}