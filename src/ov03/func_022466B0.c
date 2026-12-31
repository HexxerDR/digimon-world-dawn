#include "types.h"

typedef struct Ov03Obj
{
    u8 pad[0x14];
    s32 f14;
    u16 f18;
    u8 pad2;
    s8 f1b;
} Ov03Obj;

extern Ov03Obj *data_02253B64;
extern void sub_0224cc54(s32, s32);
extern s32 sub_0224cd08(s32, void *, s32, s32);
extern u8 g_ov03_02246368[];

void func_ov03_022466B0(s32 a)
{
    data_02253B64->f1b = -1;
    data_02253B64->f18 = data_02253B64->f18 + 1;
    if (data_02253B64->f18 < 0x78)
    {
        return;
    }
    sub_0224cc54(0, a);
    data_02253B64->f14 = sub_0224cd08(1, g_ov03_02246368, 0, 0x78);
}
