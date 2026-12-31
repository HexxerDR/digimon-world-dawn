#include "types.h"

typedef struct {
    u8 tag;
    u8 pad;
    u16 w;
    s32 x;
} Ov03Blk;

s32 func_02228E70(void *a, void *b);
s32 func_02227EC4(u16 v);
s32 func_02227EDC(s32 v);
void func_02229738(s32 v);
void func_02228004(void *p, s32 v, s32 n);
s32 func_022289D8(s32 a, void *p, s32 b, void *c, void *d);

extern u8 data_02251C4C[];
extern u8 data_022515CC[];
extern u32 data_0225154C[];

s32 func_ov03_022290E0(s32 mode, u8 *obj, s32 *cnt, u8 *a3)
{
    Ov03Blk *p;
    u8 *q;

    if (mode != 1) {
        (*cnt)++;
        return mode;
    }
    q = obj + 0xc;
    p = (Ov03Blk *)(obj + 0x24);
    if (func_02228E70(a3 + 8, q + 0x10) < 0) {
        (*cnt)++;
        return mode;
    }
    if (func_02227EC4(p->w) == 0) {
        (*cnt)++;
        return mode;
    }
    if (p->tag == 7) {
        if (func_02227EDC(p->x) == -2) {
            func_02229738(0x14);
        } else if (func_02227EDC(p->x) == -3) {
            func_02229738(0x15);
        } else {
            func_02229738(0x18);
        }
        return -1;
    }
    func_02228004(data_02251C4C, 0, 0x6a0);
    if (func_022289D8(0, p, func_02227EC4(*(u16 *)(q + 0xa)), data_02251C4C, data_022515CC) < 0) {
        (*cnt)++;
        return mode;
    }
    if ((data_0225154C[3] & data_0225154C[2]) == 0) {
        return mode;
    }
    *cnt = 0;
    return 2;
}
