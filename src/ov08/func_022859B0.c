#include "types.h"
#include "ov08_x.h"

void func_0204F384(s32);
void func_0204F99C(s32);

void func_ov08_022859B0(u8 *p)
{
    u16 i;
    for (i = 0; i < 4; i++) {
        u8 *q = p + i;
        if (q[0xD2] != 0) {
            func_0204F384(((s8 *)q)[0xCE]);
            func_0204F99C(q[0xCA]);
        }
    }
}
