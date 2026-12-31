#include "types.h"

typedef struct { u8 b[240]; } B240;
extern u8 *data_02253B50;
extern u8 data_02250104[];
extern s32 sub_0201a1c0(void *, void *, s32);
extern void sub_020a9658(s32, void *);

void func_ov03_02244768(s32 x)
{
    u8 *d;
    u8 *base;
    u32 k;
    u8 *b;
    u8 *a;
    u8 t0;
    u8 t1;

    d = data_02253B50;
    base = d + (x << 8);
    *(B240 *)(d + 0x400) = *(B240 *)base;
    d[0x4f4] = (u8)x;
    if (sub_0201a1c0(base + 0xc0, data_02250104, 4) != 0) {
        data_02253B50[0x4f5] = 0;
    } else {
        data_02253B50[0x4f5] = 1;
    }
    if (sub_0201a1c0(base + 0xc8, data_02250104, 4) != 0 ||
        sub_0201a1c0(base + 0xcc, data_02250104, 4) != 0) {
        data_02253B50[0x4f6] = 0;
    } else {
        data_02253B50[0x4f6] = 1;
    }
    sub_020a9658(base[0xd0], data_02253B50 + 0x4f0);
}
