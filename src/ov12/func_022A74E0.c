#include "types.h"
#include "ov12_n.h"
#include "ov12_q.h"

extern s32 g_arm9_022AB700;
extern s32 *sub_02082478(s32);
extern s32 sub_020824b8(s32);
extern void sub_0207c078(s32, s8, s32);
extern u32 sub_02080abc(void);
extern s32 sub_0202b828(s32);
extern void sub_022a74c0(u8 *);
extern void sub_022a7478(u8 *);

void func_ov12_022A74E0(s32 a, s32 b, s32 c) {
    s32 r;
    u8 *p;
    s32 changed;
    u16 *q;
    p = (u8 *)sub_02082478(g_arm9_022AB700);
    r = sub_020824b8(c);
    changed = 0;
    if (a != -1) {
        q = *(u16 **)(p + 0x4C);
        if (*q != a) {
            changed = 1;
            *q = a;
        }
    }
    if (changed == 1) {
        switch (**(u16 **)(p + 0x4C)) {
        case 0:
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x118), 1, -1);
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x11C), 2, -1);
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x120), 4, -1);
            break;
        case 1:
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x118), 0, -1);
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x11C), 3, -1);
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x120), 4, -1);
            break;
        case 2:
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x118), 0, -1);
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x11C), 2, -1);
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x120), 5, -1);
            break;
        }
    }
    if ((sub_02080abc() & 1) == 0 && sub_0202b828(r) == 0) {
        return;
    }
    switch (**(u16 **)(p + 0x4C)) {
    case 0:
        if (*(u16 *)(p + 0x5A) != 0x16) return;
        sub_022a74c0(p);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        return;
    case 1:
        if (*(u16 *)(p + 0x5A) != 0xD) return;
        sub_022a74c0(p);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        return;
    case 2:
        sub_022a7478(p);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 2;
        return;
    }
}
