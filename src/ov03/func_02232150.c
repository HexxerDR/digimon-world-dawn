#include "types.h"

extern u8 *data_02253A40;
extern void sub_0224cc54(s32, s32);
extern void sub_0224a62c(s32);
extern void sub_0224b4bc(s32);
extern void sub_0224c4b8(s32);
extern void sub_0224bad4(void *);

void func_ov03_02232150(s32 a)
{
    s32 i;
    s32 *w;

    sub_0224cc54(0, a);
    for (i = 0; i < 4; i++)
    {
        w = (s32 *)data_02253A40;
        sub_0224a62c((w + i)[0x12]);
        w = (s32 *)data_02253A40;
        sub_0224b4bc((w + i)[0]);
    }
    for (i = 0; i < 2; i++)
    {
        w = (s32 *)data_02253A40;
        sub_0224a62c((w + i)[0x10]);
    }
    for (i = 0; i < 2; i++)
    {
        w = (s32 *)data_02253A40;
        sub_0224c4b8((w + i)[0xe]);
    }
    for (i = 0; i < 10; i++)
    {
        w = (s32 *)data_02253A40;
        sub_0224c4b8((w + i)[4]);
    }
    sub_0224bad4(&data_02253A40);
}

