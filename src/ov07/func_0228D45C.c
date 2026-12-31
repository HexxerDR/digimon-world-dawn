#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x1c];
    u8 *p1c;
    u8 pad1[0x2c - 0x20];
    s32 *p;
    u8 pad2[0x38 - 0x30];
    s32 w38;
    s32 w3c;
} Obj0228D45C;

s32 sub_02030c20(void *);
s32 sub_02033ddc(void);
void func_02030714(s32);
s32 func_020307FC(void);
s32 func_ov07_0228D3B4(Obj0228D45C *);

u8 func_ov07_0228D45C(Obj0228D45C *o)
{
    s32 *q;
    s32 a;
    s32 b;
    s32 i;

    if ((sub_02030c20(o->p) & 0x14) != 0 || *o->p == sub_02033ddc()) {
        return 0;
    }
    q = o->p;
    func_02030714(q[1]);
    a = func_020307FC();
    func_02030714(o->w38);
    b = func_020307FC();
    if (a <= b) {
        return 0;
    }
    if (a != b + 1) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if (o->w3c == ((s32 *)(o->p1c + 0x17c))[i]) {
            return func_ov07_0228D3B4(o) != 0;
        }
    }
    return 0;
}
