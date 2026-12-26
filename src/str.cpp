#include "str.h"
#include "core.h"

namespace Game {

namespace {

template <typename T>
void strAppendSigned(Str& str, T value) {
    if (value >= 0) {
        strAppend(str, static_cast<unsigned long long>(value)); 
    } else {
        str.append('-');
        // avoid overflowing by casting to uint before negating
        strAppend(str, -static_cast<unsigned long long>(value));
    }
}

// https://blog.benoitblanchon.fr/lightweight-float-to-string/
void strSplitFloat(double val, unsigned long long& integral, unsigned long long& decimal, int& exponent) {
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

    constexpr double DECIMAL_PRECISION = 1e6;
    remainder *= DECIMAL_PRECISION;
    decimal = static_cast<unsigned long long>(remainder);

    // round up
    remainder -= decimal;
    if (remainder >= 0.5) {
        decimal++;
        if (decimal >= DECIMAL_PRECISION) {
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

void strAppend(Str& str, char val) {
    str.append(val);
}

void strAppend(Str& str, const char* val) {
    str.append(val);
}

void strAppend(Str& str, bool val) {
    val ? str.append("true") : str.append("false");
}

void strAppend(Str& str, signed char val) {
    strAppendSigned(str, val);
}

void strAppend(Str& str, unsigned char val) {
    strAppend(str, static_cast<unsigned long long>(val));
}

void strAppend(Str& str, short val) {
    strAppendSigned(str, val);
}

void strAppend(Str& str, unsigned short val) {
    strAppend(str, static_cast<unsigned long long>(val));
}

void strAppend(Str& str, int val) {
    strAppendSigned(str, val);
}

void strAppend(Str& str, unsigned int val) {
    strAppend(str, static_cast<unsigned long long>(val));
}

void strAppend(Str& str, long val) {
    strAppendSigned(str, val);
}

void strAppend(Str& str, unsigned long val) {
    strAppend(str, static_cast<unsigned long long>(val));
}

void strAppend(Str& str, long long val) {
    strAppendSigned(str, val);
}

void strAppend(Str& str, unsigned long long val) {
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
        str.append(digits[count]);
    }
}

void strAppend(Str& str, float val) {
    strAppend(str, static_cast<double>(val));
}

void strAppend(Str& str, double val) {
    if (val != val) {
      str.append("nan");
      return;
    }

    if (val < 0.0) {
      str.append('-');
      val = -val;
    }

    if (val / 2.0 == val) {
      str.append("inf");
      return;
    }

    unsigned long long integral;
    unsigned long long decimal;
    int exponent;
    strSplitFloat(val, integral, decimal, exponent);

    strAppend(str, integral);
    if (decimal > 0) {
        str.append('.');
        strAppend(str, decimal);
    }
    if (exponent > 0) {
        str.append('e');
        strAppend(str, exponent);
    }
    if (exponent < 0) {
        str.append("e-");
        strAppend(str, -exponent);
    }
}

void strAppend(Str& str, const void* val) {
    uptr addr = reinterpret_cast<uptr>(val);
    str.append("0x");

    constexpr char HEX_DIGITS[] = "0123456789ABCDEF";
    constexpr int HEX_DIGIT_COUNT = sizeof(uptr) * 2;
    char digits[HEX_DIGIT_COUNT];
    int count = 0;
    do {
        digits[count] = HEX_DIGITS[addr & 0xF];
        addr >>= 4;
        count++;
    } while (addr != 0);

    while (count > 0) {
        count--;
        str.append(digits[count]);
    }
}

}
