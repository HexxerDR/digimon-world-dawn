#include "types.h"
#include "ov00_t.h"

extern u8 D_022161F4[];

u8 *func_ov00_021FFDCC(u32 i)
{
    if (i >= 0x30) {
        return NULL;
    }
    return D_022161F4 + i * 0x58;
}
