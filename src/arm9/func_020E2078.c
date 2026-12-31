#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_021FA8AC;
extern void sub_020e210c(void);
extern void sub_020e20e8(void);
extern void sub_020e20d4(u8 *);

void func_arm9_020E2078(void)
{
    u8 *p = sub_02082320((char *)sub_020e210c, 0x110);
    *(void **)(p + 0x10) = (void *)sub_020e20e8;
    sub_020e20d4(p);
    g_arm9_021FA8AC = sub_020824b8(p);
}
