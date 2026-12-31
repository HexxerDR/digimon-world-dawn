#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u8 b[4];
} B4;

extern u8 *data_02253BA0;
extern u8 data_0225026C[];
extern u8 data_0224ACB4[];
extern void sub_0200283c(s32, s32, s32);
extern s32 sub_0224cd08(s32, void *, s32, s32);

s32 func_ov03_0224ADEC(s32 a, s32 mode, s32 c, s32 d)
{
    s32 pad[1];
    B4 t;
    u8 *p;
    s32 r;

    t = *(B4 *)data_0225026C;
    if (mode == 1) {
        p = data_02253BA0;
    } else {
        p = data_02253BA0 + 0xc;
    }
    if (p[9] != 0) {
        return 0;
    }
    if (mode == 1) {
        sub_0200283c(0x4001050, c, (s8)t.b[a]);
    } else {
        sub_0200283c(0x4000050, c, (s8)t.b[a]);
    }
    r = sub_0224cd08(1, data_0224ACB4, (s32)p, 0xc8);
    *(s32 *)p = r;
    *(u16 *)(p + 4) = 0;
    p[8] = a;
    *(u16 *)(p + 6) = d;
    p[9] = 1;
    return 1;
}
