#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u8 pad4[0x16];
    u8 idx;
    u8 pad1b[0x149];
    s32 x;
    void *y;
    void *z;
} Big_020EA36C;

extern void sub_020ce180_r(void *, void *, void *, s32 *);
extern void *sub_020cd158_r(s32);

u8 func_arm9_020EA36C(Big_020EA36C b)
{
    s32 out[8];
    s32 r = sub_020cd834(b.w0, b.x);
    if (r < 0) {
        return 0;
    }
    sub_020ce180_r(sub_020cd158_r(r), b.y, b.z, out);
    return out[b.idx];
}
