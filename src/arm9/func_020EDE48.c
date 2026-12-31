#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_021FA8EC;

void func_arm9_020EDE48(void)
{
    void *p = sub_0208245c();

    sub_020ee3f0();
    sub_020ee380(p);
    sub_020ee344(p);
    g_arm9_021FA8EC = 0;
}
