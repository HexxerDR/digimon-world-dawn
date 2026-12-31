#include "types.h"

extern u8 g_arm9_021699E8[];
extern u16 g_arm9_0214B004;
extern u8 *func_arm9_02082478(s32);
extern void sub_0207ac54(s32);
extern void sub_0203d174(s32);
extern void sub_0204f99c(s32);
extern void sub_0204f384(s32);
extern void func_arm9_0204F208(s32);
extern void sub_0203d3dc(void);
extern void func_arm9_020823D8(u8 *);

void func_arm9_02051274(void)
{
    u8 *o = func_arm9_02082478(*(s32 *)(g_arm9_021699E8 + 8));

    if (o == 0) {
        return;
    }
    if (*(u16 *)(o + 0x34) != 0xffff) {
        sub_0207ac54(*(u16 *)(o + 0x34));
    }
    if (*(u16 *)(o + 0x32) != 0xffff) {
        sub_0207ac54(*(u16 *)(o + 0x32));
    }
    if (*(u16 *)(o + 0x30) != 0xffff) {
        sub_0207ac54(*(u16 *)(o + 0x30));
    }
    if (*(s32 *)(o + 0x38) != 0) {
        sub_0203d174(*(s32 *)(o + 0x38));
    }
    sub_0204f99c(o[0x25]);
    sub_0204f384(*(s8 *)(o + 0x24));
    func_arm9_0204F208(1);
    func_arm9_0204F208(2);
    sub_0203d3dc();
    func_arm9_020823D8(o);
    g_arm9_0214B004 &= ~5;
    *(s32 *)(g_arm9_021699E8 + 8) = 0;
}
