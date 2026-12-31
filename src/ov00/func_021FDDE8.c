#include "types.h"
#include "ov00_t.h"

extern s32 func_ov00_021FAC98(void);
extern s32 func_ov00_021FACDC(void);
extern void func_0203D86C(s32, s32, s32, s32);

s32 func_ov00_021FDDE8(s32 a)
{
    s32 x = func_ov00_021FAC98();
    s32 r = x * 100 / func_ov00_021FACDC();
    if (a != 0) {
        func_0203D86C(r, 3, a, 2);
    }
    return r;
}
