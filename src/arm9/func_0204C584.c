#include "types.h"
#include "arm9_aa.h"

s32 func_arm9_0204C584(u16 *pal, u8 *f)
{
    s32 i;
    s32 n;
    s32 idx;
    n = 0;
    i = 0;
    idx = *(s16 *)(f + 8);

    if (*(s16 *)(f + 10) > 0) {
        for (; i < *(s16 *)(f + 10); i++, idx++) {
            s32 t = ((u16 *)*(u8 **)(f + 0xc))[i];
            s32 c = pal[idx];
            if ((c & 0x7fff) != (t & 0x7fff)) {
                s32 cr = c & 0x1f;
                s32 tr = t & 0x1f;
                s32 cg = c & 0x3e0;
                s32 cb = c & 0x7c00;
                s32 tg = t & 0x3e0;
                s32 tb = t & 0x7c00;
                if (cr < tr) {
                    cr = cr + *(s16 *)(f + 0x10);
                    if (cr > tr) cr = tr;
                } else if (cr > tr) {
                    cr = cr - *(s16 *)(f + 0x10);
                    if (cr < tr) cr = tr;
                }
                if (cg < tg) {
                    cg = cg + *(s16 *)(f + 0x12);
                    if (cg > tg) cg = tg;
                } else if (cg > tg) {
                    cg = cg - *(s16 *)(f + 0x12);
                    if (cg < tg) cg = tg;
                }
                if (cb < tb) {
                    cb = cb + *(s16 *)(f + 0x14);
                    if (cb > tb) cb = tb;
                } else if (cb > tb) {
                    cb = cb - *(s16 *)(f + 0x14);
                    if (cb < tb) cb = tb;
                }
                pal[idx] = (u16)(cr | (cb | cg));
                n++;
            }
        }
    }
    return n;
}
