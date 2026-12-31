#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02227BF4[];

u8 func_ov01_021FFB94(void)
{
    return *(s32 *)(DAT_02227BF4 + 0xC) == 0;
}
