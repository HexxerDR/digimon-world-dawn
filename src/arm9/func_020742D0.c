#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_cb_0217EC5C[];

void func_arm9_020742D0(u8 *out, u32 mask, s32 kind)
{
    s32 n;
    s32 *t;
    s32 i;
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
    out[4] = 0;
    out[5] = 0;
    out[6] = 0;
    out[7] = 0;
    out[8] = 0;
    out[9] = 0;
    out[10] = 0;
    out[11] = 0;
    t = g_arm9_cb_0217EC5C;
    if (kind == 0) {
        for (i = 0, n = 0; i < 5; i++) {
            s32 v = t[4 + i];
            if (v != 0) {
                if (mask & (1 << (4 - i))) {
                    ((s32 *)out)[n] = v;
                }
                n++;
            }
        }
    } else {
        for (i = 0, n = 0; i < 3; i++) {
            s32 v = t[9 + i];
            if (v != 0) {
                if (mask & (2 << (2 - i))) {
                    ((s32 *)out)[n] = v;
                }
                n++;
            }
        }
    }
}






