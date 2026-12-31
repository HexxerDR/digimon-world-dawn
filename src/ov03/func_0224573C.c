#include "types.h"

typedef struct { u16 a; u16 b; } P;
extern u32 *data_02253B5C;
extern P data_02250128[];
extern u8 data_02245658[];
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern void sub_0224cc74(s32, void *);

void func_ov03_0224573C(s32 p)
{
    s32 x;
    s32 y;
    s32 i;
    s32 j;
    s32 lim;

    sub_0224a320((void *)data_02253B5C[1], 0, &x, &y);
    x = x + 8;
    lim = data_02250128[1].a;
    if (x < lim || x > 0x100) {
        for (i = 1; i < 5; i++) {
            sub_0224a3cc((s32)data_02253B5C[i], -1, x, data_02250128[i].b);
        }
        return;
    }
    x = lim;
    for (j = 1; j < 5; j++) {
        sub_0224a3cc((s32)data_02253B5C[j], -1, x, data_02250128[j].b);
    }
    sub_0224cc74(p, data_02245658);
}
