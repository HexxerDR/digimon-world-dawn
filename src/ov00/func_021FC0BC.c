#include "types.h"
#include "ov00_t.h"

s32 func_ov00_021FC0BC(s32 v, u8 *o)
{
    if (v == 0x270F) return 1;
    if (v < 2000) return *(s32 *)(o + 4) == v;
    if (v < 0x836) return o[0x1d] == v - 2000;
    if (v < 0x836 + 0x62) return o[0x1a] == v - 0x836;
    return o[0x1e] == v - 0x898;
}
