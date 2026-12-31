#include "types.h"
#include "arm9_j.h"

extern u16 g_arm9_0216C0FA[];

void func_arm9_02054074(void)
{
    u8 i = 0;
    do {
        g_arm9_0216C0FA[i] = 0xffff;
        i++;
    } while (i < 5);
}
