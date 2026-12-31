#include "types.h"
#include "arm9_aa.h"

extern u16 sub_0207a944(s32, s32, s32, u16, u16);
extern s32 func_arm9_0202EAFC(s32 a);
extern void sub_0207D260(s32, u16);

void func_arm9_0203A3B0(u8 *o)
{
    *(s32 *)(*(u8 **)(o + 0x1c) + 0x30) = sub_0207a944(0x1dd, 0x30, 0x28, 0, 0);
    *(s32 *)(*(u8 **)(o + 0x1c) + 0x34) = sub_0207a944(0x1df, 0x80, 0x28, 0, 0);
    *(s32 *)(*(u8 **)(o + 0x1c) + 0x38) = sub_0207a944(0x1e1, 0xd0, 0x28, 0, 0);
    if (func_arm9_0202EAFC(0x53) != 0) {
        *(s32 *)(*(u8 **)(o + 0x1c) + 0x3c) = sub_0207a944(0x1de, 0x30, 0x60, 0, 0);
    } else {
        *(s32 *)(*(u8 **)(o + 0x1c) + 0x3c) = sub_0207a944(0x1de, -0xd0, 0x60, 0, 0);
    }
    *(s32 *)(*(u8 **)(o + 0x1c) + 0x40) = sub_0207a944(0x1e2, 0x80, 0x60, 0, 0);
    *(s32 *)(*(u8 **)(o + 0x1c) + 0x44) = sub_0207a944(0x1e0, 0xd0, 0x60, 0, 0);
    *(s32 *)(*(u8 **)(o + 0x1c) + 0x48) = sub_0207a944(0x1e3, 0, 0x78, 1, 0);
    sub_0207D260(*(s32 *)(*(u8 **)(o + 0x1c) + 0x48), 2);
}
