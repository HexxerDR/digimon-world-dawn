#include "types.h"
#include "arm9_aa.h"

extern u8 *sub_02082320(void *, s32);
extern s32 sub_020824b8(void);
extern void sub_0205fd44(u8 *);
extern s32 g_arm9_02170F28[];
extern u8 g_arm9_0205FC94[];

s32 func_arm9_0205FB14(u8 *p)
{
    s32 i;
    u8 *o;
    s32 k;
    s32 *slot;

    slot = 0;
    i = 0;
    do {
        if (g_arm9_02170F28[i] == -1) {
            slot = &g_arm9_02170F28[i];
            break;
        }
        i++;
    } while (i < 4);
    if (slot == 0) {
        return -1;
    }
    o = sub_02082320(g_arm9_0205FC94, 0x11f);
    *slot = sub_020824b8();
    k = 0;
    *(s32 *)(o + 0x10) = 0;
    *(u16 *)(o + 0x1c) = 0;
    *(u8 *)(o + 0x1e) = *(u8 *)(p + 8);
    *(u8 *)(o + 0x1f) = *(u8 *)(p + 9);
    *(s16 *)(o + 0x20) = *(s16 *)(p + 0xa);
    *(u16 *)(o + 0x22) = *(u16 *)(p + 0xc);
    *(s32 *)(o + 0x24) = *(s32 *)p;
    *(s32 *)(o + 0x28) = *(s32 *)(p + 4);
    *(s16 *)(o + 0x2c) = *(s16 *)(p + 0xe);
    *(s16 *)(o + 0x2e) = *(s16 *)(p + 0x10);
    *(s16 *)(o + 0x30) = *(s16 *)(p + 0x12);
    *(s32 *)(o + 0x34) = *(s32 *)(p + 0x14);
    *(s16 *)(o + 0x3c) = *(s16 *)(p + 0x1c);
    *(s16 *)(o + 0x3e) = -1;
    *(s16 *)(o + 0x40) = *(s16 *)(p + 0x12) - *(s16 *)(p + 0x10);
    *(u8 *)(o + 0x49) = 0;
    *(u8 *)(o + 0x48) = *(u8 *)(p + 0x24);
    *(u16 *)(o + 0x38) = *(u16 *)(p + 0x18);
    *(u16 *)(o + 0x3a) = *(u16 *)(p + 0x1a);
    *(s32 *)(o + 0x44) = *(s32 *)(p + 0x20);
    do {
        *(u8 *)(o + k + 0x4a) = *(u8 *)(p + k + 0x25);
        k++;
    } while (k < 8);
    sub_0205fd44(o);
    return *slot;
}
