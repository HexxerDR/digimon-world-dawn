#include "types.h"
#include "ov08_x.h"


s32 func_ov08_02285748(u8 *p)
{
    s32 i = 0;
    s32 k = 0;
    Ov08Ent2C *e = g_0228CBA0;
    do {
        if (*(s32 *)(p + 4) == e->f8) {
            k = 0;
            k += func_02283E1C(p, e->f24);
            if (k == 1) {
                return g_0228CBA0[i].id;
            }
        }
        i++;
        e++;
    } while (i < 16);
    return -1;
}
