#include "types.h"

typedef struct {
    s32 w0;
    s32 w4;
    u16 h8;
    u8 pada[0x1c - 0xa];
    u8 b1c;
    u8 b1d;
    u8 pad1e[5];
    u8 b23;
    s8 b24;
    u8 pad25[3];
    s32 w28;
    s32 w2c;
    s32 a30[8];
    s32 a50[8];
    u8 pad70[8];
} E020CD184;

extern u32 g_arm9_021357C8[];
extern s8 g_arm9_0212D504[];
extern E020CD184 *sub_020cd158(s32);
extern void sub_02007528(void *, u8, s32);
extern s32 sub_0202e9d0(void);

s32 func_arm9_020CD184(void)
{
    s32 i;
    s32 j;
    s32 k;
    u8 *p;
    E020CD184 *q;

    for (i = 0, p = (u8 *)g_arm9_021357C8; i < 4 && *(s32 *)(p + 0x3a34) != 0; i++) {
        p += 0x78;
    }
    if (i < 0 || i >= 4) {
        return -1;
    }
    q = sub_020cd158(i);
    sub_02007528(q, 0, 0x78);
    q->w0 = sub_0202e9d0();
    q->w4 = g_arm9_021357C8[0x234 / 4];
    q->h8 = 0xffff;
    q->b1c = 0;
    q->b1d = 0;
    q->b23 = 4;
    q->b24 = g_arm9_0212D504[0];
    for (j = 0; j < 8; j++) {
        q->a30[j] = 0;
    }
    for (k = 0; k < 8; k++) {
        q->a50[k] = 0;
    }
    q->w28 = 0;
    q->w2c = 0;
    return i;
}


