#include "types.h"
#include "arm9_lib9.h"

extern void sub_02003ca0(u16);
extern s32 data_02134984[];

void func_arm9_02029D50(void)
{
    s32 v = data_02134984[4];
    if (v != -3 && v != 0) {
        sub_02003ca0(v);
    }
    data_02134984[4] = 0;
}
