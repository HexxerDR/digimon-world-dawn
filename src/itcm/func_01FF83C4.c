#include "types.h"

extern u32 data_027FFC2C[];
extern u32 data_027FFE00[];
extern u32 data_027FFE20[];
extern u32 data_027FFE28[];
extern u32 data_027FFE2C[];
extern u32 data_027FFE30[];
extern u32 data_027FFE38[];
extern u32 data_027FFE3C[];

void sub_01ff8294(u32, u32, u32);
u32 sub_02006b84(void);
void sub_02006b98(u32);
void sub_02005c4c(void);
void sub_02005c40(void);
void sub_02005d14(void);
void sub_02005d08(void);

void func_itcm_01FF83C4(void)
{
    const u32 rom_base = data_027FFC2C[0];

    if (rom_base >= 0x8000) {
        sub_01ff8294(rom_base, (u32)data_027FFE00, 0x160);
    }

    {
        u32 src_arm9 = data_027FFE20[0];
        u32 dst_arm9 = data_027FFE28[0];
        u32 len_arm9 = data_027FFE2C[0];
        u32 src_arm7 = data_027FFE30[0];
        u32 dst_arm7 = data_027FFE38[0];
        u32 len_arm7 = data_027FFE3C[0];
        u32 prev = sub_02006b84();

        sub_02005c4c();
        sub_02005c40();
        sub_02006b98(prev);
        sub_02005d14();
        sub_02005d08();

        src_arm9 += rom_base;
        src_arm7 += rom_base;

        if (src_arm9 < 0x8000) {
            u32 diff = 0x8000 - src_arm9;
            src_arm9 = 0x8000;
            dst_arm9 += diff;
            len_arm9 -= diff;
        }
        sub_01ff8294(src_arm9, dst_arm9, len_arm9);
        sub_01ff8294(src_arm7, dst_arm7, len_arm7);
    }
}
