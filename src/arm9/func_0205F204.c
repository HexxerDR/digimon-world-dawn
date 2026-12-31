#include "types.h"
#include "arm9_j.h"
extern u8 *sub_0205f190(s32, s32);
u32 *func_arm9_0205F204(s32 p, s32 unused1, s32 r)
{
    u32 *q;
    if (p == 0 || p == (r = -1)) {
        return NULL;
    }
    q = (u32 *)sub_0205f190(p, unused1);
    if (q == NULL) {
        return NULL;
    }
    q[2] = 0;
    return q;
}
