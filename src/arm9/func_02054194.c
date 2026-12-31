#include "types.h"

typedef struct { u16 k; u16 v; } Pair54194;
extern Pair54194 *sub_0204a05c(u32);
extern void sub_0207dcd0(u8 *, Pair54194 *);
extern u8 g_arm9_0211F518[];

u32 func_arm9_02054194(u32 id)
{
    Pair54194 *t = sub_0204a05c(0xc28);
    s32 i;
    sub_0207dcd0(g_arm9_0211F518, t);
    for (i = 0; ; i++) {
        u32 k = t[i].k;
        if (k == 0xffff) {
            break;
        }
        if (id == k) {
            return t[i].v;
        }
    }
    return 0xffff;
}
