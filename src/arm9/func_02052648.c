#include "types.h"
#include "arm9_d.h"

typedef struct { u16 h0; u16 h2; u16 h4; u16 h6; } Ent02052648;

extern u32 sub_0204a05c(u32);
extern void sub_020754a4(u32 *, u16);
extern void sub_020752f8(u32 *, u16);
extern const u8 g_arm9_02101ECC[];
extern void sub_02053700(u16, u16, s32);
extern void sub_02053660(u16, u16, s32);

void func_arm9_02052648(u8 *o, s32 x, s32 y)
{
    u32 ym;
    s32 i;
    Ent02052648 *base;
    s32 off;
    u32 *p;
    s32 v;
    u16 a;
    u16 b;
    u32 c;
    u16 d;
    u32 mask;

    if (*(u32 *)(o + 0x20) == 0) {
        *(u32 *)(o + 0x20) = sub_0204a05c(((*(s16 *)(o + 0x12) + 1) / 2) << 3);
    }
    base = *(Ent02052648 **)(o + 0x20);
    i = 0;
    if ((*(s16 *)(o + 0x12) + 1) / 2 > 0) {
        off = 0;
        a = *(u16 *)(g_arm9_02101ECC + 0x18);
        c = *(u16 *)(g_arm9_02101ECC + 0x1c);
        d = *(u16 *)(g_arm9_02101ECC + 0x1e);
        b = *(u16 *)(g_arm9_02101ECC + 0x1a);
        p = (u32 *)base;
        ym = y & 0xff;
        mask = 0xfe00ffff;
        do {
            v = x + off;
            if (v <= 0x140 && y <= 0xc0) {
                base[i].h0 = a;
                base[i].h2 = b;
                base[i].h4 = c | (*(u16 *)(o + 10) + i) | (*(u16 *)(o + 0x26) << 10) | (*(u16 *)(o + 6) << 12);
                base[i].h6 = d;
                *p = (*p & mask) | ((v & 0x1ff) << 16);
                *p = (*p & ~0xff) | ym;
                if (*(u32 *)o & 1) {
                    sub_020754a4(p, *(u16 *)(o + 0x24));
                } else {
                    sub_020752f8(p, *(u16 *)(o + 0x24));
                }
            }
            off += 0x10;
            p += 2;
            i++;
        } while (i < (*(s16 *)(o + 0x12) + 1) / 2);
    }
    if (*(u32 *)o & 0x10000000) {
        *(u32 *)(o + 0x20) = 0;
    }
    if (*(u32 *)o & 1) {
        sub_02053700(*(u16 *)(o + 10), *(u16 *)(o + 0x12), *(u32 *)(o + 0x1c));
    } else {
        sub_02053660(*(u16 *)(o + 10), *(u16 *)(o + 0x12), *(u32 *)(o + 0x1c));
    }
    *(u32 *)o = *(u32 *)o | 0x800;
}
