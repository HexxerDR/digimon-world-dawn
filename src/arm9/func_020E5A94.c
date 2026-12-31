#include "types.h"
#include "arm9_ha.h"

void sub_0204f99c(s32 a);
void sub_0204f384(s32);

void func_arm9_020E5A94(u8 *p)
{
    s32 v = p[0x51];
    s8 w;

    if (v != 0xff) {
        sub_0204f99c(v);
        p[0x51] = 0xff;
    }
    w = *(s8 *)(p + 0x50);
    if (w < 0) {
        return;
    }
    sub_0204f384(w);
    *(s8 *)(p + 0x50) = -1;
}
