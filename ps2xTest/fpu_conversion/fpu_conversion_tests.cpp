#include "runtime/ee_fpu_conversion.h"
#include <array>
#include <bit>
#include <cfenv>
#include <cstdio>
#include <utility>

int main()
{
    const std::array<std::pair<uint32_t, int32_t>, 14> cases{{
        {0x00000000u, 0}, {0x80000000u, 0}, {0x00000001u, 0},
        {0x80000001u, 0}, {0x41780000u, 15}, {0xc1780000u, -15},
        {0x41680000u, 14}, {0xc1680000u, -14},
        {0x4effffffu, 2147483520}, {0x4f000000u, INT32_MAX},
        {0xcf000000u, INT32_MIN}, {0x7f800000u, INT32_MAX},
        {0xff800000u, INT32_MIN}, {0x7fc00000u, INT32_MAX}
    }};
    const int saved = std::fegetround();
    for (int mode : {FE_TONEAREST, FE_TOWARDZERO, FE_UPWARD, FE_DOWNWARD}) {
        std::fesetround(mode);
        for (const auto& [bits, expected] : cases) {
            const auto actual = ps2_cvt_w_s(std::bit_cast<float>(bits));
            if (actual != expected) {
                std::fprintf(stderr, "%08x: got %d, expected %d (mode %d)\n",
                             bits, actual, expected, mode);
                return 1;
            }
        }
    }
    std::fesetround(saved);
    std::puts("56 conversion/rounding-mode checks passed");
}
