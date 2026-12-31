#include "types.h"
#include "arm9_d.h"

typedef struct {
    u16 a, b, c, d;
} E02053068;

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u8 b4;
    u8 b5;
    s8 b6;
    u8 pad7;
    s32 w8;
    s32 wc;
    s32 w10;
    u16 h14;
    u8 pad16[6];
    E02053068 e[16];
    u8 pad9c[4];
    u8 *buf;
} O02053068;

extern s16 *sub_0204a05c(u32);
extern void sub_02007478(s32, void *, s32);
extern u16 g_arm9_02101ECC[];
extern u8 g_arm9_021181EC[][8];
extern u8 g_arm9_02118214[][8];

void func_arm9_02053068(O02053068 *o)
{
    s32 off;
    s32 k;
    s32 x;
    s32 y;
    s32 i;
    s32 j;
    u16 hi;
    u16 v;
    s32 n; /* value cut to the maximum, later the pixel where the current part of the bar ends */
    s32 m2;
    E02053068 *e;

    if (o->b1 < 4) {
        for (i = 0; i < o->b6; i++) {
            ((u16 *)o)[14 + i] = o->h2 + i | o->b4 << 12;
        }
    } else {
        e = (E02053068 *)((u8 *)o + 0x1c);
        for (i = 0; i < (o->b6 + 1) / 2; i++) {
            e[i].a = g_arm9_02101ECC[12];
            e[i].b = g_arm9_02101ECC[13];
            e[i].c = g_arm9_02101ECC[14] | (o->h2 + i) | o->h14 << 10 | o->b4 << 12;
            e[i].d = g_arm9_02101ECC[15];
        }
    }
    o->buf = (u8 *)sub_0204a05c((o->b6 + 1) << 5);
    sub_02007478(0, o->buf, (o->b6 + 1) << 5);
    n = o->w8;
    if (n > o->w10) n = o->w10;
    m2 = o->wc;
    if (m2 > o->w10) m2 = o->w10;
    x = (o->b6 * (n * 100 / o->w10) * 8) / 100;
    y = (o->b6 * (m2 * 100 / o->w10) * 8) / 100;
    if (o->w8 > 0) {
        x = x < 1 ? 1 : x;
    }
    if (o->wc > 0) {
        y = y < 1 ? 1 : y;
    }
    for (j = 0; j < 8; j++) {
        v = g_arm9_021181EC[o->b0][j];
        if (v != 0) {
            off = j * 4;
            k = 0;
            n = x;
            hi = v << 4;
            while (k < n) {
                if (k & 1) {
                    o->buf[off] |= hi;
                    if (((k + 1) & 7) == 0) off += 0x1d;
                    else off += 1;
                } else {
                    o->buf[off] = v;
                }
                k++;
            }
            v = g_arm9_02118214[o->b0][j];
            hi = v << 4;
            n += y - x;
            while (k < n) {
                if (k & 1) {
                    o->buf[off] |= hi;
                    if (((k + 1) & 7) == 0) off += 0x1d;
                    else off += 1;
                } else {
                    o->buf[off] = v;
                }
                k++;
            }
        }
    }
    if (o->b5 != 0) {
        for (i = 0; i < (o->b6 << 5); i++) {
            if ((o->buf[i] & 0xf) == 0) o->buf[i] |= o->b5;
            if ((o->buf[i] & 0xf0) == 0) o->buf[i] |= o->b5 << 4;
        }
    }
}
