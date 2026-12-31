#include "types.h"
#include "arm9_cb.h"

typedef void (*Fn020D5AA4)(void);

extern Fn020D5AA4 g_arm9_021F8168[5];
extern void sub_020d61a4(void);
extern void sub_020d621c(void);
extern void sub_020d6234(void);
extern void sub_020d6298(void);
extern void sub_020d62b8(void);
extern void sub_020d76b4(void);
extern void sub_020d774c(void);
extern void sub_020d7764(void);
extern void sub_020d77c8(void);
extern void sub_020d77e8(void);

void func_arm9_020D5AA4(s32 a)
{
    if (a == 1) {
        g_arm9_021F8168[0] = sub_020d61a4;
        g_arm9_021F8168[1] = sub_020d621c;
        g_arm9_021F8168[2] = sub_020d6234;
        g_arm9_021F8168[3] = sub_020d6298;
        g_arm9_021F8168[4] = sub_020d62b8;
        return;
    }
    if (a == 0) {
        g_arm9_021F8168[0] = sub_020d76b4;
        g_arm9_021F8168[1] = sub_020d774c;
        g_arm9_021F8168[2] = sub_020d7764;
        g_arm9_021F8168[3] = sub_020d77c8;
        g_arm9_021F8168[4] = sub_020d77e8;
        return;
    }
}
