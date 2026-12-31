#include "types.h"
#include "ov12_n.h"
#include "ov12_q.h"
extern void func_ov12_022A6E1C(void);

extern s16 g_arm9_022AB6DC[];
extern s32 sub_0202A7C4(s32, s16, s32);
extern void sub_0202b93c(s16, s16, s16, s16, u16, s32);
extern s32 *sub_02082478(s32);
extern void sub_022a76b4(s32, s32, s32, s32, s32, s32, s32);
extern void sub_0207f324(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_0207f710(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_0203df2c(s32);
extern void sub_0207ef4c(s32, s16, s32, s32, u16);

void func_ov12_022A6B40(u8 *p) {
    s16 *t;
    s32 i;
    s32 j;
    u8 *q;
    t = g_arm9_022AB6DC;
    *(s16 *)(*(u8 **)(p + 0x4C)) = 0;
    *(s32 *)(p + 0x70) = sub_0202A7C4(0x30, *(s16 *)(*(u8 **)(p + 0x4C)), (u32)func_ov12_022A6E1C);
    for (i = 0, j = 0; i < 3; i++, j += 4) {
        sub_0202b93c(t[j], t[j + 1], t[j + 2], t[j + 3], 0, *(s32 *)(p + 0x70));
    }
    q = (u8 *)sub_02082478(*(s32 *)(p + 0x70));
    sub_022a76b4(0, *(s32 *)(p + 0x30), 7, 6, 0, 2, 0);
    sub_0207f324(*(s32 *)(p + 0x1C) + 0x30, 0xBA, 1, 10, 4, 6, 0, 0x1B, 0x18, 4, 0x40, 0x40);
    sub_0207f710(*(s32 *)(p + 0x1C) + 0x30, 1, 10, 4, 0xC, 0, 0x20, 0x18, 4, 0x40, 0x40);
    sub_0207f710(*(s32 *)(p + 0x1C) + 0x30, 1, 10, 0xC, 0x12, 8, 0x25, 8, 4, 0x40, 0x40);
    q[0x50] = 0;
    sub_0207ef4c(0xC, 4, sub_0203df2c(0x34), 0, 0x38);
    sub_0207ef4c(0xC, 10, sub_0203df2c(0x35), 0, 0x58);
}
