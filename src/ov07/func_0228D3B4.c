#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x2c];
    s32 *p;
} Obj0228D3B4;

s32 sub_02030c20(void *);
s32 sub_02033ddc(void);
u8 sub_0228d440(Obj0228D3B4 *, s32);

s32 func_ov07_0228D3B4(Obj0228D3B4 *o)
{
    u8 v[3];
    s32 i;

    if ((sub_02030c20(o->p) & 0x14) != 0 || *o->p == sub_02033ddc()) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        v[i] = sub_0228d440(o, (s16)i);
    }
    if (v[0] != 0 && v[1] != 0 && v[2] != 0) {
        return 1;
    }
    return 0;
}
