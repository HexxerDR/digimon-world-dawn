#include "types.h"
#include "arm9_d.h"

typedef unsigned long long u64;

extern u32 sub_02028cd8(u64, u64);

u16 *func_arm9_0203D88C(u64 val, s32 n, u16 *out, u32 flags)
{
    u64 tbl[14] = {
        0ULL, 1ULL, 10ULL, 100ULL, 1000ULL, 10000ULL, 100000ULL,
        1000000ULL, 10000000ULL, 100000000ULL, 1000000000ULL,
        10000000000ULL, 100000000000ULL, 1000000000000ULL
    };
    u32 orig = flags;
    s32 started = 0;
    s32 d;
    u64 p;
    u16 glyph;

    do {
        p = tbl[n];
        d = (u16)sub_02028cd8(val, p);
        if (d != 0) {
            glyph = d + 1;
            if (!started) {
                started = 1;
            }
            val -= (u64)d * p;
        } else {
            if (n == 1) {
                flags = 1;
            }
            if ((flags & 1) == 0 && !started) {
                glyph = 0;
            } else {
                glyph = 1;
            }
        }
        out[0] = glyph;
        out = out + 1;
        n--;
    } while (n != 0);
    if (orig & 4) {
        *out++ = 0x5d;
    }
    if (orig & 8) {
        *out++ = 0x5c;
    }
    if (orig & 2) {
        *out++ = 0xc;
    }
    *out = 0xffff;
    return out;
}
