#include "types.h"

typedef struct {
    u8 p0[0xa];
    u16 h0a;
    u8 b0c;
    u8 p1[0x29];
    u16 h36;
} Hc1S;

u8 *sub_02093bb0(s32);
u32 sub_02093b38(void);
void sub_02095dc4(s32);
s32 sub_02094508(Hc1S *, s32, u8 *);
s32 sub_02094470(Hc1S *, u8 *, s32);
s32 sub_02094390(s32, Hc1S *, s32, u8 *);
void sub_020941a8(s32, u8 *);

void func_arm9_0209464C(Hc1S *s)
{
    s32 r6;
    s32 r5;
    u8 *r4;
    u32 mode;
    s32 idx;
    s32 v;
    u8 *e;

    r6 = -1;
    r4 = sub_02093bb0(0x10);
    sub_02093bb0(1)[0xb] = 1;
    mode = sub_02093b38();
    switch (mode) {
    case 3:
    {
        r5 = r4[0xd11];
        if (s->h0a == 0 || s->b0c == 0) {
            sub_02095dc4(s->h36);
        } else if (s->h0a == 1 || s->b0c == 0x20) {
            sub_02095dc4(s->h36);
            r6 = sub_02094508(s, r4[0xd10], r4 + 0x300);
        } else {
            r6 = sub_02094508(s, r4[0xd10], r4 + 0x300);
        }
    break;
    }
    case 4:
    {
        idx = r4[0xd0f];
        e = r4 + idx * 0xc0 + 0x400;
        v = *(u16 *)(e + 0xa6) - 1;
        r5 = v & 0xff;
        r6 = sub_02094470(s, r4, v);
        if (r6 >= 0) {
            e = r4 + 0x447;
            idx = r4[0xd0f];
            e[idx * 4] = e[idx * 4] | 0x80;
        }
    break;
    }
    case 5:
    {
        r5 = r4[0xd11];
        idx = r4[0xd0f];
        r6 = sub_02094508(s, 1, r4 + 0x300 + idx * 0x24);
        if (r6 >= 0) {
            e = r4 + 0x300;
            idx = r4[0xd0f];
            e[idx * 0x24] = (e[idx * 0x24] & ~0xf) | 1;
        }
    break;
    }
    default:
        return;
    }
    if (r6 < 0) {
        return;
    }
    sub_020941a8(sub_02094390(r6, s, r5, r4), r4);
}
