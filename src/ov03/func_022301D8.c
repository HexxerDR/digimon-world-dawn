#include "types.h"
#include "ov03_hb.h"

extern s32 *data_02253A38;
extern void sub_0224cc48(s32, s32);
extern void sub_0224c4b8(s32);
extern void func_0224BAD4(void *);

void func_ov03_022301D8(void)
{
    if (data_02253A38 == 0) return;
    sub_0224cc48(0, data_02253A38[1]);
    sub_0224c4b8(*data_02253A38);
    func_0224BAD4(&data_02253A38);
}
