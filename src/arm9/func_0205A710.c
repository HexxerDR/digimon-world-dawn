#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02170E60[];
extern u32 g_arm9_021357C8[];
extern u8 g_0211FA10[];

void sub_020297d0(u32 *, u8 *, s32, u8 *);
void sub_02029ccc(void);

void func_arm9_0205A710(void)
{
    s32 *p;
    p = (s32 *)g_arm9_02170E60;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    sub_020297d0(g_arm9_021357C8, g_0211FA10, 0, (u8 *)p);
    sub_02029ccc();
}
