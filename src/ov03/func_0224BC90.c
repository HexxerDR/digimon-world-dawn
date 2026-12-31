#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

typedef struct { u16 x, y; } Hb0224BC90P;

typedef struct {
    u8 pad0[0x28];
    Hb0224BC90P a;
    Hb0224BC90P b;
    u8 pad30[8];
    u8 f : 1;
} Hb0224BC90;

extern Hb0224BC90 *data_02253BB4;

s32 func_ov03_0224BC90(Hb0224BC90P *out)
{
    Hb0224BC90 *p = data_02253BB4;
    if (!p->f) {
        *out = p->b;
        return 0;
    }
    *out = p->a;
    return 1;
}
