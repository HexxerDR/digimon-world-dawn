#include "types.h"
#include "arm9_aa.h"
#include "nitro_hwreg.h"

typedef struct {
    u16 h0;
    u16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
} Ent2B2A4;

extern Ent2B2A4 g_arm9_02134A58[];
extern s16 *sub_0204a05c(u32);
extern u8 *func_arm9_02062370(s32);
extern u8 *func_arm9_02062338(s32);
extern void sub_0207edac(s16 *, s16 *, s32, s32);

s16 *func_arm9_0202B2A4(u8 *obj)
{
    s16 *res;
    s32 k;
    s32 i;
    Ent2B2A4 *e;
    u8 *q;
    s16 b[2];
    s16 a[2];

    res = sub_0204a05c(0x81);
    i = 0;
    res[0] = 0;
    k = i;
    for (; i < 0x20 && obj[i + 0x2c] != 0xff; i++) {
        res[k + 1] = -1;
        res[k + 2] = -1;
        e = &g_arm9_02134A58[(s16)obj[i + 0x2c]];
        if (e->h0 != 0 && (e->h0 & 0x28) == 0) {
            res[0] = i + 1;
            if ((e->h0 & 0x10) != 0 && (e->h0 & 0x40) != 0) {
                if (((reg_GX_POWCNT & 0x8000) >> 15) == 1) {
                    q = func_arm9_02062370(e->h2);
                } else {
                    q = func_arm9_02062338(e->h2);
                }
                sub_0207edac(b, a, 0, 0);
                res[k + 1] = *(s16 *)(q + 2) - b[1];
                res[k + 2] = *(s16 *)(q + 6) - a[1];
            } else {
                res[k + 1] = e->h4;
                res[k + 2] = e->h6;
                if ((*(u16 *)(obj + 0x22) & 0x40) != 0) {
                    res[k + 1] = res[k + 1] + e->h8 / 2;
                    res[k + 2] = res[k + 2] + e->ha / 2;
                }
            }
        }
        k += 2;
    }
    return res;
}
