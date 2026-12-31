#include "types.h"
#include "ov03_hb.h"

extern void sub_02005ce4(void *, s32);
extern void sub_020032fc(void *, s32, s32);
extern void sub_02249ee0(s32);
extern void sub_0224cc54(s32, s32);
extern void *data_02253B58;

void func_ov03_02244E7C(s32 a)
{
    sub_02005ce4(data_02253B58, 0x600);
    sub_020032fc(data_02253B58, 0, 0x600);
    sub_02249ee0((s32)data_02253B58);
    sub_0224cc54(1, a);
}
