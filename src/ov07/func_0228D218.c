#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[4];
    s32 id;
} Inner0228D218;

typedef struct {
    u8 pad[0x1cc];
    s32 t[1];
} Sub0228D218;

typedef struct {
    u8 pad0[0x1c];
    Sub0228D218 *sub;
    u8 pad1[0x2c - 0x20];
    Inner0228D218 *in;
    u8 pad2[0x34 - 0x30];
    s32 v;
    s32 key;
} Obj0228D218;

void func_02030714(s32);
s32 func_020307FC(void);
void sub_0204a05c(s32);
s32 *func_02032DB8(s32);

u8 func_ov07_0228D218(Obj0228D218 *o)
{
    s32 a;
    s32 b;
    s32 *p;

    func_02030714(o->in->id);
    a = func_020307FC();
    func_02030714(o->key);
    b = func_020307FC();
    sub_0204a05c(0xc);
    if (a != b - 1) {
        return 0;
    }
    p = func_02032DB8(o->key);
    if (o->in->id != *p) {
        return 0;
    }
    return o->v == o->sub->t[b];
}
