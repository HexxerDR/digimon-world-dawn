#include "types.h"

void sub_020b1318(u8 *, u8 *, s32);
extern s8 g_arm9_0211BB74[];
extern s8 g_arm9_0211BB78[];
extern s8 g_arm9_0211BB7C[];

/* 3-byte groups to 4 output characters (sub_020b1318 per group), then the tail is padded and mapped in place */
void func_arm9_020B11DC(u8 *src, u8 *dst, s32 len, s32 mode)
{
    s8 *tab;
    u8 *start;
    u8 *p;
    s32 rem;
    s32 n;
    s8 c;

    start = dst;
    rem = len;
    switch (mode) {
    case 1:
        tab = g_arm9_0211BB74;
        break;
    case 2:
        tab = g_arm9_0211BB78;
        break;
    default:
        tab = g_arm9_0211BB7C;
        break;
    }
    if (len > 0) {
        do {
            n = (len >= 3) ? 3 : len;
            sub_020b1318(src, dst, n);
            rem = rem - 3;
            dst = dst + 4;
            src = src + 3;
        } while (rem > 0);
    }
    p = dst;
    if (len % 3 == 1) {
        p = dst - 2;
    } else if (len % 3 == 2) {
        p = dst - 1;
    }
    *dst = 0;
    if (dst <= start) {
        return;
    }
    do {
        dst = dst - 1;
        if (dst >= p) {
            *dst = tab[2];
        } else {
            c = *(s8 *)dst;
            if (c <= 0x19) {
                *dst = c + 0x41;
            } else if (c <= 0x33) {
                *dst = c + 0x47;
            } else if (c <= 0x3d) {
                *dst = c - 4;
            } else if (c == 0x3e) {
                *dst = tab[0];
            } else if (c == 0x3f) {
                *dst = tab[1];
            }
        }
    } while (dst > start);
}
