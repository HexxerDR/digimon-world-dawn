#include "types.h"

extern u8 *sub_0208245c(void);
extern void sub_0203D390(s32);
extern void sub_0203d424(s32, s32);
extern void sub_0202d01c(s32, s32, s32);
extern s32 sub_0202d05c(void);
extern void func_arm9_020823D8(u8 *);

void func_arm9_02044A68(void)
{
    u8 *p = sub_0208245c();

    switch (*(s32 *)(p + 0x1c)) {
    case 0:
        sub_0203D390(*(s16 *)(p + 0x26) / 100 + 0x22);
        sub_0203d424(*(s16 *)(p + 0x26) % 100, *(s32 *)(p + 0x6c));
        sub_0203D390(*(s16 *)(p + 0x28) / 100 + 0x22);
        sub_0203d424(*(s16 *)(p + 0x28) % 100, *(s32 *)(p + 0x70));
        sub_0202d01c(*(u16 *)(p + 0x2a), *(s32 *)(p + 0x6c), *(s32 *)(p + 0x70));
        *(s32 *)(p + 0x1c) = 0x12c;
        break;
    case 0x12c:
        if (sub_0202d05c() == -1) return;
        func_arm9_020823D8(p);
        break;
    }
}
