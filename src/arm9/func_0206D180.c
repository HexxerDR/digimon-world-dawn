#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    u8 *p8;
    u8 padc[0x14];
    s32 w20[6];
    u16 h38;
    u8 pad3a[0x38];
    u16 h72;
    u16 h74;
    u8 pad76[0x4dc - 0x76];
} P06D180;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} B06D180;

extern P06D180 g_arm9_0217F9A0[];
extern B06D180 *sub_0204fbdc(u8);
extern u8 *sub_02032ba4(s32);
extern u8 *func_arm9_02032E4C(u16);
extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);
extern s32 sub_0203334c(u8, s16, s16, u16, u16);
extern s32 sub_020332d4(u8, s16, s16, u16, u16);

void func_arm9_0206D180(s16 idx)
{
    s32 i;
    P06D180 *p;
    B06D180 *b;
    u8 *c;
    u8 *ent;
    s32 k;
    u16 v;

    p = &g_arm9_0217F9A0[idx];
    b = sub_0204fbdc(p->b0);
    c = sub_02032ba4(*(s32 *)(p->p8 + 4));
    if ((p->b1 & 1) == 0) {
        return;
    }
    k = 0;
    i = 0;
    for (; i < 6; i++) {
        if (i == 5) {
            v = *(u16 *)(c + 0x2e);
        } else if (i == 4) {
            v = 0xffff;
        } else {
            v = ((u16 *)(p->p8 + 0x54))[k++];
        }
        ent = func_arm9_02032E4C(v);
        if (ent != 0) {
            if ((p->h74 & 1) != 0) {
                sub_0207ad14(p->w20[i]);
                p->w20[i] = sub_0203334c(ent[4], (b->he + (p->h2 + 2)) << 3, i * 0x10 + ((b->h10 + (p->h4 + 3)) << 3), p->h38, 0xffff);
            } else {
                sub_0207ac54(p->w20[i]);
                p->w20[i] = sub_020332d4(ent[4], (b->he + (p->h2 + 2)) << 3, i * 0x10 + ((b->h10 + (p->h4 + 3)) << 3), p->h38, 0xffff);
            }
        }
    }
}
