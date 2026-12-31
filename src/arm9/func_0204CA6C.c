#include "types.h"
#include "arm9_aa.h"

void func_arm9_0204CA6C(u32 c, s32 n, s32 step, u16 *pal)
{
    s16 i = 0;
    s16 tr = c & 0x1f;
    s16 tg = (c & 0x3e0) >> 5;
    s16 tb = (c & 0x7c00) >> 10;

    if (n > 0) {
        do {
            u32 col = pal[i];
            s16 cr = col & 0x1f;
            s16 cg = (col & 0x3e0) >> 5;
            s16 cb = (col & 0x7c00) >> 10;
            if (cr != tr) {
                if (cr > tr) {
                    cr = cr - step;
                    if (cr < tr) cr = tr;
                } else if (cr < tr) {
                    cr = cr + step;
                    if (cr > tr) cr = tr;
                }
            }
            if (cg != tg) {
                if (cg > tg) {
                    cg = cg - step;
                    if (cg < tg) cg = tg;
                } else if (cg < tg) {
                    cg = cg + step;
                    if (cg > tg) cg = tg;
                }
            }
            if (cb != tb) {
                if (cb > tb) {
                    cb = cb - step;
                    if (cb < tb) cb = tb;
                } else if (cb < tb) {
                    cb = cb + step;
                    if (cb > tb) cb = tb;
                }
            }
            pal[i] = cr | ((cb << 10) | (cg << 5));
            i++;
        } while (i < n);
    }
}
