#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_021FA8E0;
extern void sub_020e8cd4(void);
extern void sub_020e8c70(void);
extern void sub_020e8be8(u8 *);

void func_arm9_020E8B70(s32 a)
{
    u8 *p = sub_02082320((char *)sub_020e8cd4, 0x110);
    *(void **)(p + 0x10) = (void *)sub_020e8c70;
    *(s32 *)(p + 0x1c) = -1;
    *(s32 *)(p + 0x20) = 0;
    *(s32 *)(p + 0x24) = a;
    *(s32 *)(p + 0x28) = 0;
    sub_020e8be8(p);
    g_arm9_021FA8E0 = sub_020824b8(p);
}
