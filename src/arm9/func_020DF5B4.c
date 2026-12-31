#include "types.h"
#include "arm9_cb.h"

typedef struct Blk { u32 w[48]; } Blk;
extern u8 *g_arm9_021FA888;

s32 func_arm9_020DF5B4(Blk *src)
{
    s32 i;
    u8 *p;

    if (src == 0) {
        return 0;
    }
    i = 0;
    p = g_arm9_021FA888 + 0x80;
    for (; i < 4; i++, p += 0xd0) {
        if (p != 0 && p[0xc0] == 0) {
            *(Blk *)p = *src;
            p[0xc0] = 0xf0;
            *(s32 *)(g_arm9_021FA888 + 0x3c0) = 1;
            return 1;
        }
    }
    return 0;
}
