#include "types.h"
#include "arm9_cb.h"

extern s32 sub_02097440(u8 *);
extern s32 sub_0209744c(u8 *);

s32 func_arm9_020DCE94(u8 *p, s32 i)
{
    s32 r = -1;
    u8 *q;
    s32 off;

    if (i < 0 || i >= 16) {
        return -1;
    }
    off = i * 12;
    q = p + 0x40;
    switch (sub_02097440(q + off)) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        if (sub_0209744c(q + off) != 0) {
            r = 4;
        } else {
            r = 3;
        }
        break;
    }
    return r;
}
