#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u32 c : 20;
    u32 f : 10;
    u32 x : 2;
} B02033B88;

extern u8 *sub_02032BA4(s32);
extern B02033B88 *sub_02033c34(s32);
extern void sub_020330b8(s32);

s32 func_arm9_02033B88(s32 id, s32 d)
{
    B02033B88 *p;
    s16 v;
    if (sub_02032BA4(id)[0x3b] == 0) {
        return 0;
    }
    p = sub_02033c34(id);
    v = p->f + d;
    if (v > 999)
        v = 999;
    else if (v < 0)
        v = 0;
    if (v >= 100)
        sub_020330b8(id);
    p->f = v;
    return p->f;
}

