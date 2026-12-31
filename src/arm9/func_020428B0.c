#include "types.h"
#include "arm9_j.h"

extern s32 func_arm9_02049800(s32);
extern void sub_02203628(void);
extern void sub_02042818(s32, s32);

void func_arm9_020428B0(s32 p)
{
    s32 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    sub_02203628();
    sub_02042818(a, b);
}
