#include "types.h"
#include "arm9_cb.h"

extern void sub_0205fa10(void);
extern s16 *sub_0204a05c(u32);
extern void sub_020194ec(s32, s32, s32, s32, s16 *);

static inline s32 ilog2_0205F974(s32 x)
{
    s32 r;
    asm { clz x, x }
    r = 31 - x;
    return r;
}

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
} E0205F974;

s32 func_arm9_0205F974(s32 a, u8 *tbl)
{
    s32 sz;
    s16 *p;
    s32 v = 0x63;
    s16 i;
    if (ilog2_0205F974(v) <= 0) {
        sz = 4;
    } else {
        sz = (ilog2_0205F974(v) + 1) * 4 * 2;
    }
    p = sub_0204a05c(sz);
    sub_020194ec((s32)tbl, 0x63, 0xc, (s32)sub_0205fa10, (a == 0 ? p : p));
    i = 0;
    while (i < 0x63) {
        if (((E0205F974 *)tbl)[i].w0 == 0) {
            return i;
        }
        i++;
    }
    return i;
}

