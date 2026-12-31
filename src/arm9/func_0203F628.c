#include "types.h"

extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_02049880(s32);
extern void func_022046CC(s32, s32, s32, s32, s32, s32);

void func_arm9_0203F628(s32 p)
{
    u16 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    s32 c = func_arm9_02049800(p);
    s32 d = func_arm9_02049800(p);
    s32 e = func_arm9_02049800(p);
    u16 f = func_arm9_02049800(p);
    func_arm9_02049880(p);
    func_022046CC(a, b, c, d, e, f);
}
