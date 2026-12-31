#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F8180;
void sub_020d638c(void);

void func_arm9_020D63C4(void)
{
    sub_0208245c();
    sub_020d638c();
    g_arm9_021F8180 = 0;
}
