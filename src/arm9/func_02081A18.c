#include "types.h"
#include "arm9_lib9.h"

extern void sub_020074a4(u32, void *, u32);
extern u8 data_021EDB70[];

void func_arm9_02081A18(void)
{
    sub_020074a4(0, data_021EDB70, 0x600);
}
