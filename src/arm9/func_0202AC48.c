#include "types.h"
#include "nitro_hwreg.h"

extern u16 g_arm9_02134A58[];
extern void sub_0202b484(void *, s32);
extern void sub_0202b438(void *, s32);
extern void sub_0202b6e8(void *, s32);
extern void sub_0202b618(void *, s32);

void func_arm9_0202AC48(u8 *p)
{
    s16 buf[4];
    s32 i;
    u16 *e;
    s32 m;

    m = (reg_GX_POWCNT & 0x8000) >> 15;

    for (i = 0; i < 0x20; i++) {
        s32 id = p[0x2c + i];
        if (id == 0xff) continue;
        e = (u16 *)((u8 *)g_arm9_02134A58 + id * 12);
        if (e[0] & 2) {
            if (m == 1) sub_0202b484(buf, e[1]);
            else sub_0202b438(buf, e[1]);
            e[2] = buf[0];
            e[3] = buf[1];
            e[4] = buf[2];
            e[5] = buf[3];
        } else if (e[0] & 0x10) {
            if (m == 1) sub_0202b6e8(buf, e[1]);
            else sub_0202b618(buf, e[1]);
            e[2] = buf[0];
            e[3] = buf[1];
            e[4] = buf[2];
            e[5] = buf[3];
        }
    }
}
