#pragma once
#include <cstdint>
#include <cstring>

// R5900 CVT.W.S truncates toward zero, independent of host rounding mode.
// Clamp before casting: converting NaN/out-of-range floats is undefined in C++.
inline int32_t ps2_cvt_w_s(float value)
{
    uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    if ((bits & 0x7f800000u) >= 0x4f000000u)
        return (bits & 0x80000000u) ? INT32_MIN : INT32_MAX;
    return static_cast<int32_t>(value);
}
