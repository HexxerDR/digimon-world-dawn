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
s32 func_02228D98(void *p, void *q);
s32 func_022289C8(s32 v);

extern u8 data_022515CC[];
extern s32 data_02251520[];

s32 func_ov03_022291E8(s32 mode, u8 *obj, s32 *cnt, u8 *a3)
{
    Ov03Blk *p;
    u8 *q;
    s32 r;

    if (mode != 0) {
        (*cnt)++;
        return mode;
    }
    q = obj + 0xc;
    p = (Ov03Blk *)(obj + 0x24);
    if (func_02228E70(a3, q + 0x10) < 0) {
        (*cnt)++;
        return mode;
    }
    if (func_02227EC4(p->w) == 0) {
        (*cnt)++;
        return mode;
    }
    if (p->tag == 7) {
        s32 *px = &p->x;

        if (func_02227EDC(*px) == -2) {
            func_02229738(0x14);
        } else if (func_02227EDC(*px) == -3) {
            func_02229738(0x15);
        } else {
            func_02229738(0x18);
        }
        return -1;
    }
    if (p->tag != 1) {
        (*cnt)++;
        return mode;
    }
    r = func_02228D98(&p->x, data_022515CC);
    if (r < 0) {
        if (r == -2) {
            func_02229738(0x16);
            return -1;
        }
        (*cnt)++;
        return mode;
    }
    data_02251520[0] = func_022289C8(func_02227EC4(*(u16 *)(q + 0xc)));
    *cnt = 0;
    return 1;
}
