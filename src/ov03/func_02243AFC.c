#include "types.h"

extern s32 sub_0224bb24(s32, s32);
extern void sub_0224b704(s32, s32, void *);
extern s32 sub_0224a950(s32, s32, s32);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern void sub_0224a358(s32, s32, s32);
extern s32 sub_0224cd08(s32, void *, s32, s32);
extern u8 *data_02253B48;
extern u8 data_022500AC[];
extern u8 data_0224389C[];

void func_ov03_02243AFC(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    data_02253B48 = (u8 *)sub_0224bb24(0x20, 4);
    data_02253B48[0x1b] = (u8)a;
    data_02253B48[0x19] = (u8)b;
    data_02253B48[0x1a] = (u8)e;
    sub_0224b704(c, d, data_02253B48 + 0x10);
    *(s32 *)data_02253B48 = sub_0224a950(0, data_022500AC[a], 1);
    sub_0224a3cc(*(s32 *)data_02253B48, -1, c, d + e);
    sub_0224a358(*(s32 *)data_02253B48, -1, 1);
    *(s32 *)(data_02253B48 + 0xc) = sub_0224cd08(0, data_0224389C, 0, 0x80);
}
