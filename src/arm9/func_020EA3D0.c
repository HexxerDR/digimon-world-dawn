#include "types.h"
#include "arm9_cb.h"

typedef struct { s32 w0; u8 pad[0x160]; s32 x; } Big_020EA3D0;

u8 func_arm9_020EA3D0(Big_020EA3D0 b)
{
    s32 r = sub_02030b2c(b.w0);
    if (r != -1) {
        return r;
    }
    r = sub_020cd834(b.w0, b.x);
    if (r >= 0) {
        return r + 0x64;
    }
    return 0xc8;
}
