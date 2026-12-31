#include "types.h"
#include "ov00_t.h"

extern s32 func_02033908(void);
extern void func_0203D86C(s32, s32, s32, s32);

s32 func_ov00_021FDDB8(s32 a)
{
    s32 r = func_02033908();
    if (a != 0) {
        func_0203D86C(r, 6, a, 0);
    }
    return r;
}
