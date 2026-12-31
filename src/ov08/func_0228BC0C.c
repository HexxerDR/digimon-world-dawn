#include "types.h"
#include "ov08_x.h"

u16 func_ov08_0228BC0C(Ov08Ent164 *p)
{
    u16 i;
    for (i = 0; i < 0x28; i++) {
        if (p == &g_02135A50[i]) {
            return i;
        }
    }
}
