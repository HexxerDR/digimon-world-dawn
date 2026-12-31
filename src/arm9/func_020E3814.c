#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_021FA8B8[];
extern void sub_020e38a8(void);
extern void sub_020e3884(void);
extern void sub_020e3870(u8 *);

void func_arm9_020E3814(void)
{
    u8 *p = sub_02082320((char *)sub_020e38a8, 0x110);
    *(void **)(p + 0x10) = (void *)sub_020e3884;
    sub_020e3870(p);
    g_arm9_021FA8B8[1] = sub_020824b8(p);
}
