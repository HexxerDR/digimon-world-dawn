#include "types.h"

s32 sub_02093bb0(s32);
void sub_0209464c(s32);

void func_arm9_020947D4(void *pv) {
    s16 *ph = (s16 *)pv;
    s32 *pw = (s32 *)pv;
    u8 *g = (u8 *)sub_02093bb0(0x10);
    if (ph[0] == 5) {
        if (ph[1] == 0) {
            return;
        }
        switch (pw[2]) {
        case 0xd:
            g[0xd14] = 1;
            return;
        case 0xf:
            g[0xd14] = 2;
            return;
        case 0x11:
            g[0xd14] = 3;
            return;
        default:
            g[0xd14] = 4;
            return;
        }
    } else if (ph[0] == 7) {
        sub_0209464c(pw[1]);
    }
}
