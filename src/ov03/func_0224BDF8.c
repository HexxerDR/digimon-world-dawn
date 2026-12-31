#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u16 x0, y0, x1, y1;
} S_0224BDF8R;

typedef struct {
    u8 pad0[0x28];
    u16 x;
    u16 y;
    u8 pad2c[0xc];
    u8 lo : 1;
    u8 f : 1;
} S_0224BDF8;

extern S_0224BDF8 *data_02253BB4;

s32 func_ov03_0224BDF8(S_0224BDF8R *r)
{
    S_0224BDF8 *p = data_02253BB4;
    if (!p->f) {
        return 0;
    }
    if (r->x0 > p->x) {
        return 0;
    }
    if (r->x1 < p->x) {
        return 0;
    }
    if (r->y0 > p->y) {
        return 0;
    }
    if (r->y1 < p->y) {
        return 0;
    }
    return 1;
}
