#include "types.h"
#include "arm9_j.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s8 d;
} E;

extern E g_arm9_021397C4[];

void func_arm9_02034438(void)
{
    E *g = g_arm9_021397C4;
    s32 i;
    for (i = 0; i < 8; i++) {
        g[i].a = -1;
        g[i].b = 0;
        g[i].c = 0;
        g[i].d = -1;
    }
}
