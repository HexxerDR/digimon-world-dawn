#include "types.h"

extern s32 sub_02014810(s32, s32);
extern s32 func_02006B84(void);
extern void func_02006B98(s32 v);
extern void sub_02016408(s32);
extern u8 *data_02253B68;

void func_ov03_02247598(s32 idx)
{
    s32 v;
    u16 m;

    if (sub_02014810(idx, 2) == 0) {
        m = ~(1 << idx);
        v = func_02006B84();
        ((u16 *)data_02253B68)[1] &= m;
        ((u16 *)data_02253B68)[2] &= m;
        ((u16 *)data_02253B68)[3] &= m;
        ((u16 *)data_02253B68)[4] &= m;
        ((u16 *)data_02253B68)[5] &= m;
        ((u16 *)data_02253B68)[6] &= m;
        func_02006B98(v);
        sub_02016408(idx);
    } else {
        v = func_02006B84();
        ((u16 *)data_02253B68)[3] = ((u16 *)data_02253B68)[3] & ~(1 << idx);
        ((u16 *)data_02253B68)[4] = ((u16 *)data_02253B68)[4] | (1 << idx);
        func_02006B98(v);
    }
}
