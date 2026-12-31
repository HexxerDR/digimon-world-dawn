#include "types.h"

void sub_02005CE4(u16 *p, u32 n);
void sub_02003434(u8 *, s32, s32);
void sub_02003364(u8 *, s32, s32);
void sub_02003294(u8 *, s32, s32);
void sub_020031c4(u8 *, s32, s32);
void sub_020033cc(u8 *, s32, s32);
void sub_020032fc(u8 *, s32, s32);
void sub_0200322c(u8 *, s32, s32);
void sub_0200315c(u8 *, s32, s32);
void sub_02081a18(void);
extern u8 data_021EDB70[];
extern s32 g_arm9_02126F94[];

void func_arm9_02081A34(void)
{
    u32 k;

    sub_02005CE4((u16 *)data_021EDB70, 0x600);
    k = g_arm9_02126F94[1];
    switch (k) {
    case 0:
        sub_02003434(data_021EDB70, 0, 0x600);
        break;
    case 1:
        sub_02003364(data_021EDB70, 0, 0x600);
        break;
    case 2:
        sub_02003294(data_021EDB70, 0, 0x600);
        break;
    case 3:
        sub_020031c4(data_021EDB70, 0, 0x600);
        break;
    case 4:
        sub_020033cc(data_021EDB70, 0, 0x600);
        break;
    case 5:
        sub_020032fc(data_021EDB70, 0, 0x600);
        break;
    case 6:
        sub_0200322c(data_021EDB70, 0, 0x600);
        break;
    case 7:
        sub_0200315c(data_021EDB70, 0, 0x600);
        break;
    }
    sub_02081a18();
}
