#include "types.h"

s32 func_02093990(u16 *p, s32 n);
void func_02007528(void *p, u8 v, s32 n);
void func_02093634(u16 *dst, u32 v, s32 k, s32 n);

// Template: CPSi_big_sqr (pokebw2 biginteger.c:182)
void func_arm9_020933A8(u16 *dst, u16 *src, s32 n)
{
    s32 len = func_02093990(src, n);
    s32 doubleLen = len * 2;
    s32 inner;
    s32 outer;
    s32 k;
    s32 j;
    u32 product;

    if (doubleLen < n) {
        func_02007528(dst + doubleLen, 0, (n - doubleLen) * 2);
    }

    for (k = 0; k < len; k++) {
        s32 idx = k * 2;
        u32 sq;

        if (idx >= n) {
            break;
        }
        sq = (u32)src[k] * src[k];
        dst[idx] = (u16)sq;
        if (idx == n - 1) {
            break;
        }
        dst[idx + 1] = (u16)(sq >> 16);
    }

    for (outer = 0; outer < len; outer++) {
        for (inner = outer + 1; inner < len && (j = outer + inner) < n; inner++) {
            product = (u32)src[inner] * src[outer];

            if (product <= 0x7fff8000) {
                func_02093634(dst, product * 2, j, n);
            } else {
                func_02093634(dst, product, j, n);
                func_02093634(dst, product, j, n);
            }
        }
    }
}

