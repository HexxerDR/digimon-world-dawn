#include "types.h"
#include "arm9_cb.h"

extern u16 g_arm9_cb_0211803C[];

s32 func_arm9_020CCF04(u16 *a, u16 *b)
{
    s32 i = 0;
    if (a[0] != 0xffff) {
        do {
            u16 ka;
            u16 kb;
            if (a[i] == 0xffff) {
                ka = 0xffff;
            } else {
                ka = g_arm9_cb_0211803C[a[i]];
            }
            if (b[i] == 0xffff) {
                kb = 0xffff;
            } else {
                kb = g_arm9_cb_0211803C[b[i]];
            }
            if (ka == 0xffff && kb == 0xffff) {
                return 0;
            }
            if (ka > kb || kb == 0xffff) {
                return 1;
            }
            if (ka < kb) {
                break;
            }
            i++;
        } while (a[i] != 0xffff);
    }
    return -(b[i] != 0xffff);
}

