#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214C480[];
extern void sub_0204c1e4(void);
extern void sub_0204ceb4(s16, s16, s32, s32, s32, void *);

void func_arm9_0204CE60(s32 a, s32 b, s32 c, s32 d, s16 e)
{
    sub_0204c1e4();
    sub_0204ceb4(a, b, c, d, e, g_arm9_0214C480);
}
