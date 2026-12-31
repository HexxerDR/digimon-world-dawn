#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x24];
    s16 *p24;
    s32 w28;
} O02076DB4;

extern s16 g_arm9_02126C88[];
extern void func_arm9_02076E38(void);

void func_arm9_02076DB4(O02076DB4 *o)
{
    s32 i;
    s32 j;
    s32 k;

    *o->p24 = 1;
    o->w28 = sub_0202a7c4(1, *o->p24, func_arm9_02076E38);
    for (i = 0, j = 0; i < 2; i++, j += 4) {
        k = 0;
        sub_0202b93c(g_arm9_02126C88[j], g_arm9_02126C88[j + 1], g_arm9_02126C88[j + 2], g_arm9_02126C88[j + 3], k, o->w28);
    }
}
