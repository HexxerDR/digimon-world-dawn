#include "types.h"
#include "ov07_i.h"

u8 func_ov07_02297C08(u8 *p)
{
    return *(s32 *)(p + 0x54) == -1;
}
