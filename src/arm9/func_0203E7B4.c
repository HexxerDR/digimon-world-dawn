#include "types.h"
#include "arm9_j.h"

extern u8 data_0214B208[];

u8 *func_arm9_0203E7B4(u32 p0)
{
    if (p0 < 0x10) {
        return (u8 *)&data_0214B208 + p0 * 0x88;
    }
    return 0;
}
