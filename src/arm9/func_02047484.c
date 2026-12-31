#include "types.h"
#include "arm9_j.h"

u32 sub_0208245c(void);
void sub_020474c4(u32, u8 *, u32 *);

/* Two separate objects: a literal per symbol (docs/RECIPES.md). */
extern u8 g_arm9_0214AFF9;
extern u32 g_arm9_0214AFF8;

void func_arm9_02047484(void)
{
    u32 r = sub_0208245c();
    sub_020474c4(r, &g_arm9_0214AFF9, &g_arm9_0214AFF8);
}
