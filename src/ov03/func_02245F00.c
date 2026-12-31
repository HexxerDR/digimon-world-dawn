#include "types.h"
#include "ov03_hb.h"

typedef volatile u8 vu8;

extern u8 *data_02253B60;
extern u8 data_02245E3C[];
extern void sub_02011350(void *);
extern s32 sub_02011bf8(void *);
extern s32 sub_02011bb0(void *);
extern void sub_0224cc48(s32, s32);
extern void sub_0224bad4(void *);

s32 func_ov03_02245F00(void)
{
    u8 *p;
    vu8 *q;
    s32 w;

    p = data_02253B60 + 0x1000;
    p[0xb84] = 1;
    sub_02011350(data_02253B60 + 0x13b8);
    if (*(u16 *)(data_02253B60 + 0x13b8) != 2) {
        if (sub_02011bf8(data_02245E3C) != 2) {
            return 0;
        }
        do {
            sub_02011350(data_02253B60 + 0x13b8);
        } while (*(u16 *)(data_02253B60 + 0x13b8) != 2);
    }
    if (sub_02011bb0(data_02245E3C) != 2) {
        return 0;
    }
    w = *(s32 *)(data_02253B60 + 0x1b80);
    if (w != 0) {
        sub_0224cc48(0, w);
    }
    q = data_02253B60;
    q = q + 0x1000;
    while (q[0xb84] != 2) {
    }
    sub_0224bad4((void *)&data_02253B60);
    return 1;
}

