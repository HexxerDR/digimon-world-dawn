#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_021FA8A0[];
extern void sub_020e1a2c(void);
extern void sub_020e1a08(void);
extern void sub_020e19f4(u8 *);

void func_arm9_020E1998(void)
{
    u8 *p = sub_02082320((char *)sub_020e1a2c, 0x110);
    *(void **)(p + 0x10) = (void *)sub_020e1a08;
    sub_020e19f4(p);
    g_arm9_021FA8A0[1] = sub_020824b8(p);
}
