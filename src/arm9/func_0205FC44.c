#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_02170F28[];

void func_arm9_0205FC44(s32 h)
{
    u8 *p = (u8 *)func_arm9_02060024();
    s32 i;
    if (p == 0) {
        return;
    }
    sub_0205fcd4(p);
    func_arm9_020823D8(p);
    i = 0;
    do {
        if (h == g_arm9_02170F28[i]) {
            g_arm9_02170F28[i] = -1;
            return;
        }
        i++;
    } while (i < 4);
}
