#include "types.h"
#include "arm9_cb.h"

typedef struct { s32 a; u16 b; s16 pad; s32 c; } E_0205F5E8;
extern E_0205F5E8 data_02139854[];

s16 func_arm9_0205F5E8(void)
{
    s32 i;
    s32 n;
    E_0205F5E8 *p;
    i = 0;
    n = 0;
    p = data_02139854;
    for (; i < 0x63; i++) {
        u16 v = p->b;
        if (v != 0xffff && v >= 0x8f && v <= 0x120) {
            n++;
        }
        p++;
    }
    return n;
}
