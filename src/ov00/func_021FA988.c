#include "types.h"
#include "ov00_t.h"

extern s32 func_ov00_021FAC88(void);
extern s32 func_ov00_021FA95C(s32);

s32 func_ov00_021FA988(void)
{
    s32 v = func_ov00_021FAC88();
    if (v == -1) {
        return 0;
    }
    return func_ov00_021FA95C(v);
}
