#include "types.h"
#include "arm9_d.h"

extern void sub_02079ff0(void);
extern u8 *sub_02082320(void *, s32);
extern s32 sub_020824b8(void);
extern s32 sub_020306dc(s32);
extern s32 sub_02030714(s32);
extern void func_arm9_02077924(void);
extern s32 g_arm9_02181C38[];
extern u8 g_arm9_02077B60[];

void func_arm9_02077A44(s32 a, s32 b)
{
    u8 *o;

    if (g_arm9_02181C38[5] != 0) return;
    sub_02079ff0();
    o = sub_02082320(g_arm9_02077B60, 0x123);
    g_arm9_02181C38[2] = sub_020824b8();
    g_arm9_02181C38[5] = (s32)o;
    *(u16 *)(o + 0x1c) = 0;
    *(u16 *)(o + 0x1e) = 0;
    *(u16 *)(o + 0x20) = 0;
    *(u16 *)(o + 0x22) = 0;
    *(u16 *)(o + 0x24) = 1;
    *(s32 *)(o + 0x30) = a;
    *(s32 *)(o + 0x34) = b;
    *(s32 *)(o + 0x28) = sub_020306dc(a);
    *(s32 *)(o + 0x2c) = sub_020306dc(b);
    switch (sub_02030714(b)) {
    case 0:
        *(u16 *)(o + 0x26) = 4;
        break;
    case 1:
        *(u16 *)(o + 0x26) = 0;
        break;
    case 2:
        *(u16 *)(o + 0x26) = 1;
        break;
    case 3:
    case 5:
        *(u16 *)(o + 0x26) = 2;
        break;
    case 4:
        *(u16 *)(o + 0x26) = 3;
        break;
    }
    *(u8 *)(o + 0x50) = 1;
    *(void (**)(void))(o + 0x10) = func_arm9_02077924;
}
