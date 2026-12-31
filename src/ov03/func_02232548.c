#include "types.h"

typedef struct Ov03Obj2
{
    u8 pad[0x58];
    s32 f58;
    u8 pad2[0x63 - 0x5c];
    s8 f63;
} Ov03Obj2;

extern Ov03Obj2 *data_02253A40;
extern u32 *sub_0224a620(s32, s32);
extern void sub_0224a9d0(s32, s32, s32);
extern void sub_0224a358(s32, s32, s32);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern u16 data_0224FBA4[];
extern u16 data_0224FBA6[];

void func_ov03_02232548(void)
{
    s32 r4;
    u32 *t;

    if (data_02253A40->f63 <= 0xb)
    {
        r4 = 0x44;
    }
    else
    {
        r4 = 0x45;
    }
    t = sub_0224a620(data_02253A40->f58, 0);
    sub_0224a9d0(0, r4, (s32)t);
    sub_0224a358(data_02253A40->f58, -1, 2);
    sub_0224a3cc(data_02253A40->f58, -1, data_0224FBA4[data_02253A40->f63 * 2], data_0224FBA6[data_02253A40->f63 * 2]);
}
