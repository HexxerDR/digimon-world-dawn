#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_021FA89C;
extern void sub_020e16c4(void);
extern void sub_020e16a0(void);
extern void sub_020e168c(u8 *);

void func_arm9_020E1630(void)
{
    u8 *p = sub_02082320((char *)sub_020e16c4, 0x110);
    *(void **)(p + 0x10) = (void *)sub_020e16a0;
    sub_020e168c(p);
    g_arm9_021FA89C = sub_020824b8(p);
}
