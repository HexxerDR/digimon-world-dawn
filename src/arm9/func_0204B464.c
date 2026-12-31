#include "types.h"
#include "arm9_ca.h"
typedef struct { u16 a; u16 b; } P0204B464;
extern P0204B464 g_arm9_0214C358[];
extern P0204B464 g_arm9_0214C368[];
void func_arm9_0204B464(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        g_arm9_0214C358[i].a = 0;
        g_arm9_0214C358[i].b = 0;
        g_arm9_0214C368[i].a = 0;
        g_arm9_0214C368[i].b = 0;
    }
}
