#include "types.h"
#include "arm9_cb.h"

extern void sub_020604e8(void);
extern void sub_02060524(void);
extern void sub_0207ad14(s32);
extern s32 g_arm9_021FA8CC;

void func_arm9_020E5D40(void)
{
    s32 *p = (s32 *)sub_0208245c();
    sub_020604e8();
    sub_02060524();
    if (p[8] >= 0) {
        sub_0207ad14(p[8]);
        p[8] = -1;
    }
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021FA8CC = 0;
}
