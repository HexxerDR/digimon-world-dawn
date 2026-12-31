#include "types.h"
#include "ov12_n.h"
extern void func_ov12_022A74E0(void);

extern u32 sub_0202E4F8(s32, s16, s16, u16, s32, s32, s32, s16);
extern s32 sub_0202A7C4(s32, s16, s32);
extern void sub_0202BA14(s32, s32, s32);
extern s32 *sub_02082478(s32);

void func_ov12_022A7358(u8 *p) {
    s32 i;
    *(s16 *)(*(u8 **)(p + 0x4C)) = 0;
    *(s32 *)(*(u8 **)(p + 0x1C) + 0x118) = sub_0202E4F8(0x218, 0x38, 0xA0, 9, 0, 0, 0, 1);
    *(s32 *)(*(u8 **)(p + 0x1C) + 0x11C) = sub_0202E4F8(0x218, 0x78, 0xA0, 9, 0, 0, 0, 2);
    *(s32 *)(*(u8 **)(p + 0x1C) + 0x120) = sub_0202E4F8(0x218, 0xB8, 0xA0, 9, 0, 0, 0, 4);
    *(s16 *)(*(u8 **)(p + 0x4C)) = 0;
    *(s32 *)(p + 0x70) = sub_0202A7C4(0, *(s16 *)(*(u8 **)(p + 0x4C)), (u32)func_ov12_022A74E0);
    for (i = 0; i < 3; i++) {
        sub_0202BA14((s16)((s32 *)(*(u8 **)(p + 0x1C) + 0x118))[i], 0, *(s32 *)(p + 0x70));
    }
    *(s16 *)((u8 *)sub_02082478(*(s32 *)(p + 0x70)) + 0x50) = 0;
}
