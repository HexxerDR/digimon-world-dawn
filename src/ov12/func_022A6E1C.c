#include "types.h"
#include "ov12_n.h"
#include "ov12_q.h"

extern s32 g_arm9_022AB700;
extern s32 *sub_02082478(s32);
extern s32 sub_020824b8(s32);
extern void sub_0208118c(void);
extern void sub_0208119c(void);
extern void sub_022a76b4(s32, s32, s32, s32, s32, s32, s32);
extern void sub_022A7B0C(s32);
extern void sub_02286030(s32);
extern void sub_0207f710(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u32 sub_02080abc(void);
extern s32 sub_0202b828(s32);
extern void sub_022A6D28(u8 *);
extern void sub_0207EEE8(s32, s32, s32, s32);

void func_ov12_022A6E1C(s32 a, s32 b, u8 *q) {
    s32 r;
    s32 changed;
    u8 *p;
    s32 x;
    u16 *h;
    p = (u8 *)sub_02082478(g_arm9_022AB700);
    r = sub_020824b8((s32)q);
    changed = 0;
    sub_0208118c();
    sub_0208119c();
    if (a != -1) {
        h = *(u16 **)(p + 0x4C);
        if (*h != a) {
            *h = a;
            changed = 1;
        }
    }
    if (q[0x50] == 0) {
        x = *(s32 *)(p + 0x28);
        if (*(s32 *)(x + 4) != -1) {
            sub_022a76b4(1, x, 7, 0xC, 0x14, 2, 1);
            q[0x50] = 1;
        } else {
            sub_022A7B0C(1);
            q[0x50] = 2;
        }
    } else if (q[0x50] == 1) {
        if (*(s32 *)(p + 0x60) != 1 && *(s32 *)(*(u8 **)(p + 0x28) + 4) == -1) {
            sub_022A7B0C(1);
            if (**(u16 **)(p + 0x4C) == 1) {
                sub_02286030(0);
            }
            q[0x50] = 2;
        }
    } else if (q[0x50] == 2) {
        x = *(s32 *)(p + 0x28);
        if (*(s32 *)(x + 4) != -1) {
            sub_022a76b4(1, x, 7, 0xC, 0x14, 2, 1);
            if (**(u16 **)(p + 0x4C) == 1) {
                sub_02286030(*(s32 *)(p + 0x28));
            }
            q[0x50] = 1;
        }
    }
    if (changed == 1) {
        switch (**(u16 **)(p + 0x4C)) {
        case 0:
            sub_02286030(*(s32 *)(p + 0x30));
        sub_0207f710(*(s32 *)(p + 0x1C) + 0x30, 1, 10, 4, 6, 0, 27, 24, 4, 0x40, 0x40);
        sub_0207f710(*(s32 *)(p + 0x1C) + 0x30, 1, 10, 4, 12, 0, 32, 24, 4, 0x40, 0x40);
        sub_0207f710(*(s32 *)(p + 0x1C) + 0x30, 1, 10, 12, 18, 8, 37, 8, 4, 0x40, 0x40);
            break;
        case 1:
            if (q[0x50] == 1) {
                sub_02286030(*(s32 *)(p + 0x28));
            } else {
                sub_02286030(0);
            }
        sub_0207f710(*(s32 *)(p + 0x1C) + 0x30, 1, 10, 4, 6, 0, 32, 24, 4, 0x40, 0x40);
        sub_0207f710(*(s32 *)(p + 0x1C) + 0x30, 1, 10, 4, 12, 0, 27, 24, 4, 0x40, 0x40);
        sub_0207f710(*(s32 *)(p + 0x1C) + 0x30, 1, 10, 12, 18, 8, 37, 8, 4, 0x40, 0x40);
            break;
        case 2:
            sub_02286030(0);
        sub_0207f710(*(s32 *)(p + 0x1C) + 0x30, 1, 10, 4, 6, 0, 32, 24, 4, 0x40, 0x40);
        sub_0207f710(*(s32 *)(p + 0x1C) + 0x30, 1, 10, 4, 12, 0, 32, 24, 4, 0x40, 0x40);
        sub_0207f710(*(s32 *)(p + 0x1C) + 0x30, 1, 10, 12, 18, 0, 37, 8, 4, 0x40, 0x40);
            break;
        }
    }
    if ((sub_02080abc() & 1) != 0 || sub_0202b828(r) != 0) {
        if (**(u16 **)(p + 0x4C) == 0) {
            sub_022A6D28(p);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 2;
            sub_0207EEE8(0x10, 4, 0xC, 2);
            sub_0207EEE8(0x10, 10, 0xC, 2);
            return;
        }
        if (**(u16 **)(p + 0x4C) == 2) {
            if (*(s32 *)(*(u8 **)(p + 0x28) + 4) != -1) {
                sub_022A6D28(p);
                *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
                return;
            }
            return;
        }
        return;
    }
    if ((sub_02080abc() & 2) != 0) {
        sub_022A6D28(p);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 2;
        return;
    }
}
