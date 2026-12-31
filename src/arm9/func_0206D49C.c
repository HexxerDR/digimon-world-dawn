#include "types.h"
#include "arm9_aa.h"

extern void sub_0207c2bc(s32, s32);
extern void sub_0207c078(s32 a, s32 b, s32 c);
extern void sub_0207c250(s32, s32);
extern void sub_0207c284(s32, s32);
extern void sub_0207c034(s32 a, s32 b, s32 c);
extern void sub_0207c21c(s32, s32);
extern void sub_0206d2d8(s32, s32);
extern void sub_0204bfa4(s32 a);
extern u8 g_arm9_0217F9A0[];
typedef struct { u8 b[0x4dc]; } E0206D49C;

void func_arm9_0206D49C(s16 i, s32 q)
{
    u8 *p;
    s32 k;

    p = &((E0206D49C *)g_arm9_0217F9A0)[i].b[0];
    if ((p[1] & 1) != 0) {
        p[0x4d8] = (p[0x4d8] == 0);
        if ((*(u16 *)(p + 0x74) & 1) != 0) {
            if (p[0x4d8] == 0) {
                k = 0;
            do {
                    sub_0207c2bc(((s32 *)(p + 0x3c))[k], 0x10);
                    k++;
                } while (k < 6);
                sub_0207c078(*(s32 *)(p + 0x60), 0, -1);
            } else {
                k = 0;
            do {
                    sub_0207c250(((s32 *)(p + 0x3c))[k], 0x10);
                    k++;
                } while (k < 6);
                sub_0207c078(*(s32 *)(p + 0x60), 1, -1);
            }
        } else if (p[0x4d8] == 0) {
            k = 0;
            do {
                sub_0207c284(((s32 *)(p + 0x3c))[k], 0x10);
                k++;
            } while (k < 6);
            sub_0207c034(*(s32 *)(p + 0x60), 0, -1);
        } else {
            k = 0;
            do {
                sub_0207c21c(((s32 *)(p + 0x3c))[k], 0x10);
                k++;
            } while (k < 6);
            sub_0207c034(*(s32 *)(p + 0x60), 1, -1);
        }
        sub_0206d2d8(i, q);
        sub_0204bfa4(0xd);
    }
}
