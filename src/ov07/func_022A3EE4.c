#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[2];
    s16 x;
} Spr022A3EE4;

Spr022A3EE4 *sub_0207c2f4(s32);

static inline u8 Step022A3EE4(s32 id)
{
    u8 d = 0;
    Spr022A3EE4 *s = sub_0207c2f4(id);

    s->x -= 0x10;
    if (s->x <= 0x98) {
        s->x = 0x98;
        d |= 1;
    }
    return d;
}

u8 func_ov07_022A3EE4(void)
{
    u8 a = 0;

    if (Step022A3EE4(6) == 1) {
        a |= 1;
    }
    if (a & 1) {
        if (Step022A3EE4(7) == 1) {
            a |= 2;
        }
    }
    if (a & 2) {
        if (Step022A3EE4(8) == 1) {
            a |= 4;
        }
    }
    if (a & 4) {
        if (Step022A3EE4(9) == 1) {
            a |= 8;
        }
    }
    return a == 0xf;
}
