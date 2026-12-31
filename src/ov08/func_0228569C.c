#include "types.h"
#include "ov08_x.h"

u32 func_02030C20(void *);
extern u8 g_0228CBA8[];

s32 func_ov08_0228569C(u8 *p, u16 id)
{
    s32 i;
    s32 k;
    Ov08Ent2C *e;
    if (func_02030C20(p) & 0x1E) {
        return -1;
    }
    i = 0;
    e = g_0228CBA0;
    k = 0;
    do {
        if (*(s32 *)(p + 4) == *(s32 *)e && id == *(u16 *)((u8 *)e + 4)) {
            k = 0;
            k += func_02283E1C(p, (u8 *)e + 0xC);
            k += func_02283E1C(p, (u8 *)e + 0x14);
            k += func_02283E1C(p, (u8 *)e + 0x1C);
            if (k == 3) {
                return *(s32 *)(g_0228CBA8 + i * 0x2C);
            }
        }
        i++;
        e++;
    } while (i < 16);
    return -1;
}
