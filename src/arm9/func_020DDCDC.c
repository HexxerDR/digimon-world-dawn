#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x1228];
    s32 w1228;
    s32 w122c;
} O020DDCDC;

extern O020DDCDC *g_arm9_021FA884;

s32 func_arm9_020DDCDC(s32 u, s32 v)
{
    O020DDCDC *o = g_arm9_021FA884;
    u32 ok = (o != 0);
    if (!ok) {
        return 0;
    }
    o->w1228 = v;
    return 1;
}
