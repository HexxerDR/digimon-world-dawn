#include "types.h"
#include "ov00_t.h"

extern u8 D_02215174[];

u8 *func_ov00_021FFDE8(u32 i)
{
    if (i >= 0x30) {
        return NULL;
    }
    return D_02215174 + i * 0x58;
}
