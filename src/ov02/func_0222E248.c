#include "types.h"

extern u8 data_02256D88[];

s32 func_ov02_0222E248(s32 idx)
{
    return (data_02256D88[idx * 0x220] & 2) == 0;
}
