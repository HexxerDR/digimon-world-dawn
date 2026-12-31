#include "types.h"
#include "arm9_bb.h"

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
} Ent020DFFC4;

typedef struct {
    u8 pad0[0x24];
    u8 b24;
    u8 b25;
    u8 pad26[8];
    s16 h2e;
    u8 pad30[2];
    s16 h32;
    s16 a34[1];
} Obj020DFFC4;

extern Ent020DFFC4 g_arm9_0211C3B8[];
extern void sub_02050304(u8, s32, s16, s32);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern u8 *sub_0203d440(s16);
extern u8 *sub_0203441c(s32);
extern void sub_0203db84(s16, u8 *);
extern void sub_02051724(u8, s32, s32, s32, s32, u8 *, s32, s32, s32);
extern void sub_0205041c(u8, s8);
extern void sub_020503dc(u8, s8);

void func_arm9_020DFFC4(Obj020DFFC4 *p)
{
    s32 n;
    s32 i;
    u8 *buf;
    Ent020DFFC4 *t;

    t = g_arm9_0211C3B8;
    if (p->h2e == -1) {
        sub_02050304(p->b24, 2, 999, 999);
        sub_0204fe74(p->b24, -1, -1, -1, -1, 0xffff);
    } else {
        buf = sub_0203d440(0x2388);
        sub_0203db84(0, sub_0203441c(t[p->a34[p->h2e] - 3].h2));
        sub_02051724(p->b25, 1, 1, 0x1e, 4, buf, 0, 2, 0x84);
    }
    n = p->h32;
    i = 0;
    if (n <= 0) {
        return;
    }
    do {
        sub_02050304(p->b24, p->a34[i], (0x80 - (n * 0x38) / 2) + i * 0x38, 0x48);
        if (i == p->h2e) {
            sub_0205041c(p->b24, p->a34[i]);
            sub_02050304(p->b24, 2, (0x80 - (p->h32 * 0x38) / 2) + p->h2e * 0x38, 0x48);
        } else {
            sub_020503dc(p->b24, p->a34[i]);
        }
        n = p->h32;
        i++;
    } while (i < n);
}
