#include "types.h"
#include "ov03_h.h"

s32 func_ov03_022387E4(void)
{
    s32 v = *(u16 *)0x027FFFA8 & 0x8000;
    return (v >> 15) != 0;
}
