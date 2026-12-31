#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x1c];
    s8 b1c;
    u8 pad1d[6];
    s8 b23;
    s8 b24;
} O020CD38C;

extern s8 g_arm9_0212D504[];
extern s32 sub_020cd310(O020CD38C *, s32);

s32 func_arm9_020CD38C(O020CD38C *o, s32 k)
{
    s32 i;
    if (sub_020cd310(o, k) == 0) {
        return 0;
    }
    switch (k) {
    case 0:
        o->b23 = o->b23 + 1;
        return 1;
    case 1:
        for (i = 0; i < 3; i++) {
            if (g_arm9_0212D504[i] == o->b24) {
                o->b24 = g_arm9_0212D504[i + 1];
                return 1;
            }
        }
        break;
    }
    return 0;
}
