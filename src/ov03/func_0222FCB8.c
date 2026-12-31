#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern s32 sub_0222fd00(s32);

void func_ov03_0222FCB8(s32 a, void (*cb)(s32, s32, s32))
{
    s32 size;
    s32 r = sub_02249f1c(sub_0222fd00(a), &size, 4);
    sub_02005ce4((void *)r, size);
    cb(r, 0, size);
    sub_02249ee0(r);
}
