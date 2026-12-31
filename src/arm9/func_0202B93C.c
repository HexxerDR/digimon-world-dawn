#include "types.h"

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
} Ent02134A58;

extern u8 *func_arm9_02082478(s32);
extern Ent02134A58 g_arm9_02134A58[];

s32 func_arm9_0202B93C(u16 a, u16 b, u16 c, u16 d, u16 e, s32 obj)
{
    u8 *o;
    s32 i;
    s32 j;

    o = func_arm9_02082478(obj);
    if (o == 0) {
        return 0;
    }
    i = 0;
    while (i < 0x20 && g_arm9_02134A58[i].f0 != 0) {
        i++;
    }
    for (j = 0; j < 0x20; j++) {
        u8 *q = o + j;
        if (q[0x2c] == 0xff) {
            q[0x2c] = i;
            g_arm9_02134A58[i].f0 = e | 1;
            g_arm9_02134A58[i].f4 = a;
            g_arm9_02134A58[i].f6 = b;
            g_arm9_02134A58[i].f8 = c;
            g_arm9_02134A58[i].fa = d;
            *(s16 *)(o + 0x24) = *(s16 *)(o + 0x24) + 1;
            break;
        }
    }
    return j;
}
