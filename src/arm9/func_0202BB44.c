#include "types.h"

typedef struct {
    u16 f0;
    u16 f2;
    u8 rest[8];
} Ent02134A58;

extern s32 func_arm9_02082478(s32);
extern Ent02134A58 g_arm9_02134A58[];

s32 func_arm9_0202BB44(s32 a, s32 b, s32 h) {
    u8 *o = (u8 *)func_arm9_02082478(h);
    s32 i;
    s32 j;
    Ent02134A58 *p;
    if (o == 0) {
        return 0;
    }
    for (i = 0, p = g_arm9_02134A58; i < 0x20 && p->f0 != 0; p++, i++) {
    }
    for (j = 0; j < 0x20; j++) {
        u8 *q = o + j;
        if (q[0x2c] == 0xff) {
            q[0x2c] = i;
            g_arm9_02134A58[i].f0 = b | 0x10;
            g_arm9_02134A58[i].f2 = a;
            (*(s16 *)(o + 0x24))++;
            break;
        }
    }
    return j;
}
