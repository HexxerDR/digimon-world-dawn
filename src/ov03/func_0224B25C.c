#include "types.h"

extern s32 data_02253BA4;
extern u16 data_02250274[];
extern u16 data_02250270[];
extern void sub_02005ce4(void *, s32);
extern void sub_020030f4(void *, s32, s32);
extern void sub_0200308c(void *, s32, s32);

void func_ov03_0224B25C(s32 unused, u8 *flag)
{
    s32 r5;
    if (*flag == 0) {
        return;
    }
    if (flag == (u8 *)data_02253BA4 + 0x794) {
        r5 = ((s32)data_02250274[0] * (s32)data_02250274[1]) << 5;
        sub_02005ce4(*(void **)((u8 *)data_02253BA4 + 0x748), r5);
        sub_020030f4(*(void **)((u8 *)data_02253BA4 + 0x748), (s32)data_02250270[0] << 5, r5);
    } else {
        r5 = ((s32)data_02250274[2] * (s32)data_02250274[3]) << 5;
        sub_02005ce4(*(void **)((u8 *)data_02253BA4 + 0x780), r5);
        sub_0200308c(*(void **)((u8 *)data_02253BA4 + 0x780), (s32)data_02250270[1] << 5, r5);
    }
    *flag = 0;
}
