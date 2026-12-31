#include "types.h"
#include "ov00_t.h"

extern u8 D_0220798C[];

u8 *func_ov00_021FA95C(s32 i)
{
    if (i < 0 || i >= 0x60) {
        return NULL;
    }
    return D_0220798C + i * 0x44;
}
