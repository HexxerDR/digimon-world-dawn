#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u16 a;
    u16 b;
} S_022451C8;

extern u32 *data_02253B5C;
extern S_022451C8 data_02250128[];
extern u8 data_022450F0[];
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern void sub_0224cc74(s32, void *);

void func_ov03_022451C8(s32 a)
{
    s32 x;
    s32 y;
    s32 i;
    s32 j;
    S_022451C8 *t;
    s32 m;
    sub_0224a320((void *)data_02253B5C[3], 0, &x, &y);
    t = data_02250128;
    x = x - 8;
    m = t[2].a;
    if (x > m) {
        for (i = 3; i < 5; i++) {
            sub_0224a3cc((s32)data_02253B5C[i], -1, x, t[i].b);
        }
        return;
    }
    x = m;
    for (j = 3; j < 5; j++) {
        sub_0224a3cc((s32)data_02253B5C[j], -1, x, t[j].b);
    }
    sub_0224cc74(a, data_022450F0);
}
