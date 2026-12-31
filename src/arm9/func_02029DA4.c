#include "types.h"
#include "arm9_lib9.h"

extern s32 sub_0200f200(void);
extern s32 sub_0200eb68(void);
extern void sub_0200eb08(u16);
extern s32 data_02134984[];

s32 func_arm9_02029DA4(void)
{
    s32 r = sub_0200f200();
    if (r != 0) {
        data_02134984[2] = sub_0200eb68();
        sub_0200eb08(data_02134984[4]);
    }
    return r;
}
