#include "types.h"
#include "arm9_lib9.h"

extern void sub_0208244c(s32);
extern s16 data_02126F94[];

void func_arm9_02081CDC(void)
{
    sub_0208244c(0xF00A);
    data_02126F94[1] = -1;
}
