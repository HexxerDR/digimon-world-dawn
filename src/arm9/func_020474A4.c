#include "types.h"
#include "arm9_j.h"

u32 sub_0208245c(void);
void sub_020474c4(u32, u8 *, u32 *);

/* Two separate objects: a literal per symbol (docs/RECIPES.md). */
extern u8 g_arm9_0214AFFE;
extern u32 g_arm9_0214AFFC;

void func_arm9_020474A4(void)
{
    u32 r = sub_0208245c();
    sub_020474c4(r, &g_arm9_0214AFFE, &g_arm9_0214AFFC);
}
