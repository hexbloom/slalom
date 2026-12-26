#include "str.h"
#include "core.h"

namespace Game {

constexpr int MAX_CSTR_LEN = 4096;

Str::Str(const char* cStr) {
    // we will not violate the const contract since we set len == capacity
    mData = const_cast<char*>(cStr);
    mCapacity = strlen(cStr, MAX_CSTR_LEN);
    mLen = mCapacity;
}

void Str::append(char c) {
    if (mLen >= mCapacity) {
        return;
    }

    mData[mLen] = c;
    mLen++;
}

void Str::append(const char* cStr) {
    int len = strlen(cStr, MAX_CSTR_LEN);
    if (cStr == nullptr || mLen + len >= mCapacity) {
        return;
    }

    for (int i = 0; i < len; ++i) {
        if (cStr[i] == '\0') {
            return;
        }
        mData[mLen] = cStr[i];
        mLen++;
    }
}

void Str::append(bool val) {
    val ? append("true") : append("false");
}

void Str::append(u64 val) {
    constexpr int DIGIT_COUNT = 20;
    char digits[DIGIT_COUNT];
    int count = 0;
    do {
        digits[count] = '0' + (val % 10);
        val /= 10;
        count++;
    } while (val != 0);

    while (count > 0) {
        count--;
        append(digits[count]);
    }
}

void Str::append(float val) {
    append(static_cast<double>(val));
}

void Str::append(double val) {
    if (val != val) {
      append("nan");
      return;
    }

    if (val < 0.0) {
      append('-');
      val = -val;
    }

    if (val / 2.0 == val) {
      append("inf");
      return;
    }

    unsigned long long integral;
    unsigned long long decimal;
    int exponent;
    splitFloat(val, integral, decimal, exponent);

    append(integral);
    if (decimal > 0) {
        append('.');
        // add leading zeroes
        u64 div = FLOAT_DECIMAL_PRECISION / 10;
        while (div > 0 && decimal / div == 0) {
            append('0');
            div /= 10;
        }
        // remove trailing zeroes
        while (decimal > 0 && decimal % 10 == 0) {
            decimal /= 10;
        }
        append(decimal);
    }
    if (exponent > 0) {
        append('e');
        append(exponent);
    }
    if (exponent < 0) {
        append("e-");
        append(-exponent);
    }
}

void Str::append(void* val) {
    uptr addr = reinterpret_cast<uptr>(val);
    append("0x");

    constexpr char HEX_DIGITS[] = "0123456789ABCDEF";
    constexpr int HEX_DIGIT_COUNT = sizeof(uptr) * 2;
    char digits[HEX_DIGIT_COUNT];
    int count = 0;
    do {
        digits[count] = HEX_DIGITS[addr & 0xF];
        addr >>= 4;
        count++;
    } while (addr != 0);

    // leading zeroes
    for (int i = count; i < HEX_DIGIT_COUNT; ++i) {
        append('0');
    }
    while (count > 0) {
        count--;
        append(digits[count]);
    }
}

// https://blog.benoitblanchon.fr/lightweight-float-to-string/
void Str::splitFloat(double val, unsigned long long& integral, unsigned long long& decimal, int& exponent) {
    constexpr double EXPONENT_THRESHOLD_POS = 1e7;
    constexpr double EXPONENT_THRESHOLD_NEG = 1e-5;

    constexpr double BINARY_POWER_OF_TEN_POS[] = { 1e256, 1e128, 1e64, 1e32, 1e16, 1e8, 1e4, 1e2, 1e1 };
    constexpr double BINARY_POWER_OF_TEN_NEG[] = { 1e-255, 1e-127, 1e-63, 1e-31, 1e-15, 1e-7, 1e-3, 1e-1, 1e0 };
    constexpr int BINARY_POWER_OF_TEN_COUNT = sizeof(BINARY_POWER_OF_TEN_POS) / sizeof(double);

    // for very large or very small values, use scientific notation 
    // this normalizes the value so it can be cast to an int to determine integral and decimal parts
    exponent = 0;
    if (val > EXPONENT_THRESHOLD_POS) {
        for (int i = 0; i < BINARY_POWER_OF_TEN_COUNT; ++i) {
            if (val >= BINARY_POWER_OF_TEN_POS[i]) {
                val /= BINARY_POWER_OF_TEN_POS[i];
                exponent += 1 << (BINARY_POWER_OF_TEN_COUNT - i - 1);
            }
        }
    }
    if (val > 0 && val <= EXPONENT_THRESHOLD_NEG) {
        for (int i = 0; i < BINARY_POWER_OF_TEN_COUNT; ++i) {
            if (val < BINARY_POWER_OF_TEN_NEG[i]) {
                val *= BINARY_POWER_OF_TEN_POS[i];
                exponent -= 1 << (BINARY_POWER_OF_TEN_COUNT - i - 1);
            }
        }
    }

    integral = static_cast<unsigned long long>(val);

    double remainder = val - integral;

    remainder *= FLOAT_DECIMAL_PRECISION;
    decimal = static_cast<unsigned long long>(remainder);

    // round up
    remainder -= decimal;
    if (remainder >= 0.5) {
        decimal++;
        if (decimal >= FLOAT_DECIMAL_PRECISION) {
            integral++;
            decimal = 0;
            if (integral >= 10 && exponent != 0) {
                exponent++;
                integral = 1;
            }
        }
    }
}

}
