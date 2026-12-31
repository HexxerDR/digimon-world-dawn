#include "types.h"
#include "arm9_d.h"

extern u8 *sub_02082320(void *, s32);
extern s32 sub_020824b8(void);
extern u8 g_arm9_0214AFF8[];
extern u8 data_0214B208[];
extern s32 g_arm9_0214B018[];
extern s32 g_arm9_0214B028[];
extern u8 g_arm9_0203E238[];
extern u8 g_arm9_02227E20[];

void func_arm9_0203E12C(void)
{
    u8 *o;
    s32 i;
    s32 j;
    s32 k;
    u16 *p;

    *(u8 **)(g_arm9_0214AFF8 + 0x1c) = g_arm9_02227E20;
    o = sub_02082320(g_arm9_0203E238, 0x126);
    *(s32 *)(g_arm9_0214AFF8 + 0x14) = sub_020824b8();
    *(s32 *)(o + 0x1c) = 0;
    *(u16 *)(o + 0x20) = 0;
    *(u16 *)(o + 0x22) = 0;
    *(s16 *)(o + 0x38) = -1;
    *(u16 *)(o + 0x5c) = 0xffff;
    *(s32 *)(o + 0x24) = 0;
    *(s32 *)(o + 0x28) = 0;
    *(s32 *)(o + 0x2c) = 0;
    *(u16 *)(o + 0x30) = 0;
    *(s32 *)(o + 0x34) = 0;
    p = (u16 *)data_0214B208;
    i = 0;
    do {
        *p = 0;
        p += 0x44;
        i++;
    } while (i < 0x20);
    *(s16 *)(g_arm9_0214AFF8 + 0xa) = -1;
    *(u16 *)(g_arm9_0214AFF8 + 0xc) = 0;
    j = 0;
    do {
        g_arm9_0214B018[j] = 0;
        j++;
    } while (j < 4);
    *(s32 *)(g_arm9_0214AFF8 + 0x10) = 0;
    *(s32 *)(g_arm9_0214AFF8 + 0x18) = 0;
    k = 0;
    do {
        g_arm9_0214B028[k] = 0;
        k++;
    } while (k < 8);
    *(s8 *)(g_arm9_0214AFF8 + 0) = -1;
    *(s8 *)(g_arm9_0214AFF8 + 4) = -1;
    *(s8 *)(g_arm9_0214AFF8 + 1) = -1;
    *(s8 *)(g_arm9_0214AFF8 + 6) = -1;
    *(s8 *)(g_arm9_0214AFF8 + 7) = -1;
    *(s8 *)(g_arm9_0214AFF8 + 2) = -1;
    *(u16 *)(g_arm9_0214AFF8 + 8) = 0;
}
