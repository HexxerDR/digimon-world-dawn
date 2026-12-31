#include "types.h"
#include "ov03_h.h"

extern void *data_02253A34;
void sub_02005ce4(void *, s32);
void sub_02003364(void *, s32, s32);
void sub_0224cc54(s32, s32);

void func_ov03_0222FF90(s32 a)
{
    sub_02005ce4(data_02253A34, 0xc0);
    sub_02003364(data_02253A34, 0, 0xc0);
    sub_0224cc54(1, a);
}
