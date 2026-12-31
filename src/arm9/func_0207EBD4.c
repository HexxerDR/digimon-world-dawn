#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_0218A490[];
void sub_020823e8(s32);

void func_arm9_0207EBD4(s32 h)
{
    s32 i;
    if (h == -1) {
        return;
    }
    i = 0;
    do {
        if (h == g_arm9_0218A490[i]) {
            sub_020823e8(h);
            g_arm9_0218A490[i] = -1;
            return;
        }
        i++;
    } while (i < 4);
}
