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

s32 func_ov03_0222901C(s32 mode, u8 *obj, s32 *cnt, u8 *a3)
{
    Ov03Blk *p;
    u8 *q;

    if (mode != 2) {
        (*cnt)++;
        return mode;
    }
    p = (Ov03Blk *)(obj + 0x24);
    q = (u8 *)((u32)obj + 0xc);
    if (func_02228E70(a3 + 0x10, q + 0x10) < 0) {
        (*cnt)++;
        return mode;
    }
    if (p->tag != 7) {
        (*cnt)++;
        return mode;
    }
    if (func_02227EC4(p->w) == 0) {
        (*cnt)++;
        return mode;
    }
    if (func_02227EDC(p->x) == 0) {
        return 100;
    }
    if (func_02227EDC(p->x) == -2) {
        func_02229738(0x14);
        return -1;
    }
    if (func_02227EDC(p->x) == -3) {
        func_02229738(0x15);
        return -1;
    }
    func_02229738(0x18);
    return -1;
}

