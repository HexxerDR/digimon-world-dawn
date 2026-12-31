#include "types.h"

extern s32 func_arm9_02049800(s32);
extern void sub_0204b694(s32, s16 *, s16 *);
extern void sub_0204b64c(s32, s32, s32);

void func_arm9_02048AD8(s32 p)
{
    s16 y;
    s16 x;
    s32 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    s32 c = func_arm9_02049800(p);
    sub_0204b694(a, &y, &x);
    sub_0204b64c(a, (s16)(y + b), (s16)(x + c));
}
