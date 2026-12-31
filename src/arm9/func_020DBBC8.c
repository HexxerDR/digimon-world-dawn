#include "types.h"
#include "arm9_cb.h"

extern s32 sub_02012ef0(void *);
extern s32 sub_020db3ac(void);
extern s32 g_arm9_021F81E0[];
extern u8 g_arm9_021F8DA0[];

void func_arm9_020DBBC8(void)
{
    if (g_arm9_021F81E0[4] == 5) {
        s32 r = sub_02012ef0(g_arm9_021F8DA0);
        if (r != 0) {
            sub_020da2f8(r);
        }
    }
    if (sub_020db3ac() != 0) {
        return;
    }
    sub_020da294(10);
}
