#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_02181C18[];
extern u32 sub_02082478_r(s32);

u32 func_arm9_020778DC(s32 h)
{
    s32 i;
    if (h == -1) {
        return 0;
    }
    i = 0;
    do {
        if (h == g_arm9_02181C18[i]) {
            return sub_02082478_r(h);
        }
        i++;
    } while (i < 8);
    return 0;
}
