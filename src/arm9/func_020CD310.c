#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s8 b1c;
    u8 pad1d[6];
    s8 b23;
    s8 b24;
} O020CD310;

extern s8 g_arm9_0212D504[];
extern s32 sub_020ccfec(s32);

s32 func_arm9_020CD310(O020CD310 *o, s32 k)
{
    s32 i;
    if (o->b1c == 0) return 0;
    switch (k) {
    case 0:
        if (o->b23 < sub_020ccfec(o->b1c)) return 1;
        break;
    case 1:
        for (i = 0; i < 3; i++) {
            if (g_arm9_0212D504[i] == o->b24) return 1;
        }
        break;
    }
    return 0;
}
