#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214C600[];
extern void sub_0204c1cc(void);
extern void sub_0204ceb4(s16, s16, s32, s32, s32, void *);

void func_arm9_0204CE0C(s32 a, s32 b, s32 c, s32 d, s16 e)
{
    sub_0204c1cc();
    sub_0204ceb4(a, b, c, d, e, g_arm9_0214C600);
}
