#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u16 a;
    u16 b;
} S_02245574;

extern u32 *data_02253B5C;
extern S_02245574 data_02250128[];
extern u8 data_022454C4[];
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern void sub_0224cc74(s32, void *);

void func_ov03_02245574(s32 a)
{
    s32 x;
    s32 y;
    s32 i;
    s32 j;
    s32 lim;

    sub_0224a320((void *)data_02253B5C[3], 0, &x, &y);
    x = x + 8;
    lim = data_02250128[3].a;
    if (x < lim || x > 0x100) {
        for (i = 3; i < 5; i++) {
            sub_0224a3cc((s32)data_02253B5C[i], -1, x, data_02250128[i].b);
        }
        return;
    }
    x = lim;
    for (j = 3; j < 5; j++) {
        sub_0224a3cc((s32)data_02253B5C[j], -1, x, data_02250128[j].b);
    }
    sub_0224cc74(a, data_022454C4);
}
