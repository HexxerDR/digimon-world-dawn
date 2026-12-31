#include "types.h"

extern u8 *data_02253B68;
extern void sub_0200ae30(void *);
extern s32 sub_0200aae0(void *, s32);
extern s32 sub_020157b8(void *);
extern s32 sub_0201534c(void *, s32, s32);
extern s32 sub_02014fe0(s32, s32);
extern void sub_0200aa98(void);

s32 func_ov03_0224780C(s32 *a)
{
    u8 buf[0x48];
    u8 *r5;
    s32 r4;
    s32 v;
    u8 *p;

    r4 = 0;
    if (*a == 0) {
        r5 = 0;
    } else {
        sub_0200ae30(buf);
        if (sub_0200aae0(buf, *a) == 0) {
            return 0;
        }
        r5 = buf;
    }
    if (sub_020157b8(r5) != 0) {
        p = data_02253B68;
        *(s32 *)(p + 0x1b144) = (s32)(p + 0x2c);
        p = data_02253B68;
        v = *(s32 *)(p + 0x1b144);
        if (v != 0) {
            if (sub_0201534c(r5, v, 0x10000) != 0) {
                p = data_02253B68;
                if (sub_02014fe0((s32)a, *(s32 *)(p + 0x1b144)) != 0) {
                    r4 = 1;
                }
            }
        }
    }
    if (r5 == buf) {
        sub_0200aa98();
    }
    return r4;
}
