#include "types.h"

extern void sub_0204ab60(u8, s32, s32, s32, s32, s32);
extern void sub_0204ab0c(u8, s32, s32, s32, s32, s32);
extern void sub_0204a1d8(s32, s32, s32, s32);
extern void sub_0204a084(s32, s32, s32, s32);

void func_arm9_02052474(s32 x, s32 y, u8 *o) {
    if (*(u32 *)o & 1) {
        sub_0204ab60(*(u16 *)(o + 4), x, y, *(s16 *)(o + 0x12), *(s16 *)(o + 0x14), *(s32 *)(o + 0x20));
        sub_0204a1d8(*(u16 *)(o + 4), *(u16 *)(o + 0xa), *(s16 *)(o + 0x12) * *(s16 *)(o + 0x14), *(s32 *)(o + 0x1c));
    } else {
        sub_0204ab0c(*(u16 *)(o + 4), x, y, *(s16 *)(o + 0x12), *(s16 *)(o + 0x14), *(s32 *)(o + 0x20));
        sub_0204a084(*(u16 *)(o + 4), *(u16 *)(o + 0xa), *(s16 *)(o + 0x12) * *(s16 *)(o + 0x14), *(s32 *)(o + 0x1c));
    }
}
