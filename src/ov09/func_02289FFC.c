#include "types.h"
#include "ov09_k.h"

extern u8 g_021357C8[];
extern u8 g_02139CFE[];

u8 func_ov09_02289FFC(u16 id)
{
    u32 i = 0;
    do {
        u32 o = i << 3;
        if (id == *(u16 *)(g_021357C8 + o + 0x4534)) {
            return *(s16 *)(g_02139CFE + o);
        }
        i = (u16)(i + 1);
    } while (i < 0x39);
    return 0;
}
