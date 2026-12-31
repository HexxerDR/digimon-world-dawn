#include "types.h"
#include "ov03_h.h"

s32 sub_0224c504(void *, void *);
void sub_0224a9d0(void *, void *, s32);

s32 func_ov03_0224A998(void *a, void *b)
{
    s32 buf[2];
    s32 r = sub_0224c504(a, buf);
    sub_0224a9d0(a, b, r);
    return r;
}
