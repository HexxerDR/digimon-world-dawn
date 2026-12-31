#include "types.h"
#include "nitro_hwreg.h"

extern u32 data_021308E0;

void sub_02003ed0(s32, void *, s32);
void sub_02003e30(s32, void *, s32);
void func_arm9_0200043C(s32);
void sub_02007478(s32, void *, s32);

void func_arm9_02003F34(void)
{
    u8 *sys;

    if (data_021308E0 != 0) {
        return;
    }
    data_021308E0 = 1;
    *(u32 *)0x027FFFF0 = 0;
    sub_02003ed0(0x7e, (void *)0x027FFFF0, 0);
    sys = (u8 *)0x027FFFF0;
    if (*(u16 *)(sys + 6) != 0) {
        do {
            func_arm9_0200043C(0x400);
        } while (*(u16 *)(sys + 6) != 0);
    }
    *(u32 *)0x027FFFB0 = 0xffffffff;
    *(s32 *)0x027FFFB4 = -0x10000;
    sub_02007478(0, (void *)0x027FFFC0, 0x28);
    *(u16 *)REG_EXMEMCNT_ADDR = *(u16 *)REG_EXMEMCNT_ADDR | 0x800;
    *(u16 *)REG_EXMEMCNT_ADDR = *(u16 *)REG_EXMEMCNT_ADDR | 0x80;
    sub_02003e30(0x7e, (void *)0x027FFFF0, 0);
    sub_02003ed0(0x7f, (void *)0x027FFFF0, 0);
}
