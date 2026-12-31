#include "types.h"
#include "ov03_hb.h"

extern u8 data_0223EB58[];
extern s32 sub_0224aecc(s32);
extern void sub_02246a40(s32, s32, s32, s32, s32);
extern void sub_02233b00(void *);

void func_ov03_0223EB8C(void)
{
    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }
    sub_02246a40(0x44, 5, 1, -1, 0);
    sub_02233b00(data_0223EB58);
}
