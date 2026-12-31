#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214C480[];
extern u8 g_arm9_0214C600[];
extern s32 *sub_0208245c(void);
extern void sub_0204c2bc(void *, void *);

void func_arm9_0204C274(void)
{
    s32 *p = sub_0208245c();
    if (p[7] == 0) {
        return;
    }
    if (p[7] != 1) {
        return;
    }
    sub_0204c2bc(g_arm9_0214D1C0, g_arm9_0214C600);
    sub_0204c2bc(g_arm9_02153DE0, g_arm9_0214C480);
}
