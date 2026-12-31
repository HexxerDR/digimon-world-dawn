#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x33];
    u8 b33;
    u8 pad34;
    s8 b35;
    u8 pad36[2];
    s32 w38;
} S20EDC5C;

extern u8 g_arm9_021391FC[];
extern S20EDC5C *sub_020edb48(void);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_020502c4(u8, s8);
extern s32 sub_0203deb4(u16);
extern s32 sub_020cd308(u8 *);
extern void sub_02051724(u8, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_020cd588(u8 *);
extern s32 sub_020ccfbc(s32);
extern s8 sub_0205014c(u16, s16, s16, u16, s32, s32, s32, s32, u8, s8);

void func_arm9_020EDC5C(s32 mode)
{
    s32 r4;
    s32 r5;
    S20EDC5C *o;

    r4 = 0;
    r5 = -1;
    o = sub_020edb48();
    if (o->w38 == mode) return;
    sub_0204fe74(o->b33, 0x15, 7, 9, 2, 0xffff);
    if (o->b35 >= 0) {
        sub_020502c4(o->b33, o->b35);
        o->b35 = -1;
    }
    switch (mode) {
    case 0:
        break;
    case 1:
        r4 = sub_0203deb4(0x12);
        r5 = -1;
        break;
    case 2:
        r4 = sub_020cd308(g_arm9_021391FC);
        r5 = 0;
        break;
    case 3:
        r4 = sub_020cd308(g_arm9_021391FC + 0x78);
        r5 = 1;
        break;
    case 4:
        r4 = sub_020cd308(g_arm9_021391FC + 0xf0);
        r5 = 2;
        break;
    case 5:
        r4 = sub_020cd308(g_arm9_021391FC + 0x168);
        r5 = 3;
        break;
    case 6:
        r4 = sub_0203deb4(0x13);
        r5 = -1;
        break;
    }
    if (r4 != 0) {
        sub_02051724(o->b33, 0x15, 0, 9, 2, r4, 0x12, 2, 0x84);
        if (r5 >= 0 && r5 <= 3) {
            o->b35 = sub_0205014c(sub_020ccfbc(sub_020cd588(g_arm9_021391FC + r5 * 0x78)), 0xac, 0x4c, 2, 0, 0, 1, 0, o->b33, -1);
        }
    }
    o->w38 = mode;
}
