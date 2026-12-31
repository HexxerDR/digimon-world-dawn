#include "types.h"

typedef struct Ov03Obj6
{
    u8 pad[0x10];
    void *f10;
} Ov03Obj6;

extern Ov03Obj6 *data_02253B5C;
extern u16 data_02250128[];
extern u8 data_02245494[];
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern void sub_0224cc74(s32, void *);

void func_ov03_022454C4(s32 p)
{
    s32 x;
    s32 y;
    s32 t;

    sub_0224a320(data_02253B5C->f10, 0, &x, &y);
    x = x + 8;
    t = data_02250128[8];
    if (x < t || x > 0x100)
    {
        sub_0224a3cc((s32)data_02253B5C->f10, -1, x, data_02250128[9]);
        return;
    }
    x = t;
    sub_0224a3cc((s32)data_02253B5C->f10, -1, x, data_02250128[9]);
    sub_0224cc74(p, data_02245494);
}
