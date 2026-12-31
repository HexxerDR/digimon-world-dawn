#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_021FA894;
extern void sub_020e0b98(void);
extern void sub_020e0b64(void);
extern void sub_020e0b3c(u8 *);

void func_arm9_020E0AE0(void)
{
    u8 *p = sub_02082320((char *)sub_020e0b98, 0x110);
    *(void **)(p + 0x10) = (void *)sub_020e0b64;
    sub_020e0b3c(p);
    g_arm9_021FA894 = sub_020824b8(p);
}
