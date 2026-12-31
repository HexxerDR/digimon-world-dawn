#include "types.h"

extern u8 g_arm9_021F5274[];

u8 *sub_0209FE30(void);
void sub_0209fe40(void);
void sub_0209fe1c(s32);
void sub_02007528(void *, u8, s32);
void sub_020A18B0(void);
void sub_020a5900(void);

void func_arm9_020A7CE0(s32 unused, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7)
{
    u8 *p;

    sub_0209fe40();
    *(s32 *)(sub_0209FE30() + 0) = a1;
    *(s32 *)(sub_0209FE30() + 4) = a2;
    *(s32 *)(sub_0209FE30() + 8) = a3;
    *(s32 *)(sub_0209FE30() + 0x10) = 0;
    *(s32 *)(sub_0209FE30() + 0x1c) = 0;
    *(u16 *)(sub_0209FE30() + 0x1a) = 0;
    *(s32 *)(sub_0209FE30() + 0xe4) = 0;
    sub_0209fe1c(0);
    *(u8 *)(sub_0209FE30() + 0xf) = 0;
    *(u8 *)(sub_0209FE30() + 0x19) = 0;
    *(u8 *)(sub_0209FE30() + 0x1af) = 0;
    p = sub_0209FE30();
    p += 0x100;
    *(u16 *)(p + 0xb6) = 0;
    *(s32 *)(sub_0209FE30() + 0x1dc) = 0;
    *(s32 *)(sub_0209FE30() + 0x200) = 0;
    *(s32 *)(sub_0209FE30() + 0x2f4) = a4;
    *(s32 *)(sub_0209FE30() + 0x2f8) = a5;
    *(s32 *)(sub_0209FE30() + 0x2fc) = a6;
    *(s32 *)(sub_0209FE30() + 0x300) = a7;
    sub_02007528(sub_0209FE30() + 0x304, 0, 0x40);
    *(s32 *)(sub_0209FE30() + 0x344) = 0;
    *(s32 *)(sub_0209FE30() + 0x464) = 0;
    *(s32 *)(sub_0209FE30() + 0x468) = 0;
    *(s32 *)(sub_0209FE30() + 0x474) = 0;
    *(s32 *)(sub_0209FE30() + 0x478) = 0;
    *(s32 *)(sub_0209FE30() + 0x47c) = 0;
    *(s32 *)(sub_0209FE30() + 0x480) = 0;
    sub_020A18B0();
    p = g_arm9_021F5274 + 4;
    *(u8 *)p = 0;
    *(u8 *)(p + 1) = 0;
    *(u16 *)(p + 2) = 0;
    sub_020a5900();
}
