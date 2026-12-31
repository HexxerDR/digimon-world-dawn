#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[4];
    s32 id;
} Inner0228D2A0;

typedef struct {
    u8 pad0[0x2c];
    Inner0228D2A0 *in;
    u8 pad1[0x8];
    s32 key;
} Obj0228D2A0;

void func_02030714(s32);
s32 func_020307FC(void);
void sub_0204a05c(s32);
s32 *func_02032DB8(s32);

u8 func_ov07_0228D2A0(Obj0228D2A0 *o)
{
    s32 a;
    s32 b;
    s32 *p;

    func_02030714(o->in->id);
    a = func_020307FC();
    func_02030714(o->key);
    b = func_020307FC();
    sub_0204a05c(0xc);
    if (a != b + 1) {
        return 0;
    }
    p = func_02032DB8(o->in->id);
    return o->key == *p;
}
