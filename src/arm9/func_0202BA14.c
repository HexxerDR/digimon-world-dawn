#include "types.h"
#include "arm9_aa.h"
#include "nitro_hwreg.h"

typedef struct {
    u16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fa;
} Ent02134A58;

extern u8 *sub_02082478(s32);
extern void sub_02006fdc(void);
extern void sub_0202b484(void *, s32);
extern void sub_0202b438(void *, s32);
extern Ent02134A58 g_arm9_02134A58[];

s32 func_arm9_0202BA14(s32 a, u16 b, s32 c)
{
    s32 mode;
    s32 i;
    s32 j;
    u8 *obj;
    Ent02134A58 *p;
    u8 *q;
    s16 tmp[4];

    mode = (s32)(reg_GX_POWCNT & 0x8000) >> 15;
    obj = sub_02082478(c);
    if (obj == 0) {
        return 0;
    }
    i = 0;
    p = g_arm9_02134A58;
    for (; i < 0x20 && p->f0 != 0; i++) {
        p++;
    }
    if (i == 0x20) {
        sub_02006fdc();
    }
    j = 0;
    do {
        q = obj + j;
        if (q[0x2c] == 0xff) {
            q[0x2c] = i;
            g_arm9_02134A58[i].f0 = b | 2;
            g_arm9_02134A58[i].f2 = a;
            if (mode == 1) {
                sub_0202b484(tmp, a);
            } else {
                sub_0202b438(tmp, a);
            }
            g_arm9_02134A58[i].f4 = tmp[0];
            g_arm9_02134A58[i].f6 = tmp[1];
            g_arm9_02134A58[i].f8 = tmp[2];
            g_arm9_02134A58[i].fa = tmp[3];
            *(s16 *)(obj + 0x24) = *(s16 *)(obj + 0x24) + 1;
            break;
        }
        j++;
    } while (j < 0x20);
    return j;
}
