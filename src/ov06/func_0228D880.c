#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x24]; u32 f24; u8 pad28[4]; u16 f2c; u16 f2e; u8 pad30[0xc]; s16 f3c; s16 f3e; u8 pad40[0x48]; s32 f88; s32 a8c[16]; s32 fcc; s32 fd0; } S0228D880;
typedef struct { u8 pad0[2]; s16 f2; u8 pad4[2]; s16 f6; } R0228D880;
extern s32 sub_02082090(u16);
extern R0228D880 *sub_020d1180(s32, s32);
extern void sub_020d131c(s32, s16, s16, s32);

void func_ov06_0228D880(S0228D880 *p)
{
    s32 x;
    s32 y;
    R0228D880 *r;
    s32 h;
    if (p->fd0 == 0) {
        x = sub_02082090(p->f2c);
        y = sub_02082090(p->f2e);
    } else if (p->fd0 == 1) {
        if (p->fcc == 0) {
            r = sub_020d1180((p->f24 & 1) == 0, p->a8c[p->fcc]);
            x = r->f2 - 0x80;
            y = r->f6 - 0x60;
            p->fcc = 1;
        } else {
            x = sub_02082090(p->f2c);
            y = sub_02082090(p->f2e);
            p->fcc = 0;
        }
    } else {
        h = p->a8c[p->fcc];
        p->fcc = (p->fcc + 1) % p->fd0;
        r = sub_020d1180((p->f24 & 1) == 0, h);
        x = r->f2 - 0x80;
        y = r->f6 - 0x60;
    }
    p->f3c = x;
    p->f3e = y;
    p->f88 = sub_02082090(0xb4) + 0x78;
    sub_020d131c((p->f24 & 1) == 0, p->f3c, p->f3e, 1);
}
