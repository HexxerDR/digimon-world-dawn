#include "types.h"

typedef struct { u32 a; u32 b; } P8;
extern u32 data_0216C104[];
extern u32 g_arm9_0216C178[];
extern P8 g_arm9_0216C130[];
extern P8 g_arm9_0216C118[];
extern P8 g_arm9_0216C160[];

void func_arm9_02053DBC(void)
{
    s32 i;
    u32 *p;
    s32 j;
    i = 0;
    do {
        data_0216C104[i] = 0;
        i++;
    } while (i < 5);
    p = g_arm9_0216C178;
    j = 0;
    do {
        g_arm9_0216C130[j].a = 0;
        *p = 0;
        g_arm9_0216C118[j].a = 0;
        g_arm9_0216C160[j].a = 0;
        j++;
        p += 0x59;
    } while (j < 3);
}
