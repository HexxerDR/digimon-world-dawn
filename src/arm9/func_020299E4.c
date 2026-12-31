#include "types.h"
#include "arm9_lib9.h"

extern s32 sub_0200f354(void);
extern s32 data_02134984[];

s32 func_arm9_020299E4(void)
{
    if (data_02134984[0] != 1) {
        return 0;
    }
    return sub_0200f354();
}
