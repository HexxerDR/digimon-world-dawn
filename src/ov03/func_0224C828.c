#include "types.h"

extern u8 *data_02253BD4;
extern s32 sub_0224bb24(s32, s32);
extern s32 sub_0224ab98(s32, s32, s32);
extern s32 sub_0224c46c(void);
extern void sub_0224c3ac(s32, s32);
extern void sub_0224c3bc(s32, s32);

void func_ov03_0224C828(void)
{
    s32 i;
    s32 off;

    data_02253BD4 = (u8 *)sub_0224bb24(0x340, 4);
    i = 0;
    off = i;
    for (; i < 2; i = i + 1) {
        *(s32 *)(data_02253BD4 + off + 0x19c) =
            sub_0224ab98(0x20, (s32)(data_02253BD4 + off), 0xc);
        *(s32 *)(data_02253BD4 + off + 0x198) = sub_0224c46c();
        *(u16 *)(data_02253BD4 + off + 0x100 + 0x88) = 0x300;
        *(u16 *)(data_02253BD4 + off + 0x100 + 0x94) = 0x400;
        sub_0224c3ac(*(s32 *)(data_02253BD4 + off + 0x198), (s32)(data_02253BD4 + off + 0x180));
        sub_0224c3bc(*(s32 *)(data_02253BD4 + off + 0x198), (s32)(data_02253BD4 + off + 0x18c));
        off = off + 0x1a0;
    }
}



