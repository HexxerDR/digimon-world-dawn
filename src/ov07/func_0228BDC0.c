#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[4];
    s32 id;
} Inner0228BDC0;

typedef struct {
    u8 pad0[0x2c];
    Inner0228BDC0 *in;
    u8 pad1[0x8];
    s32 key;
} Obj0228BDC0;

s32 sub_0203d720(s32);
void sub_0203db84(s32, s32);
void sub_0202c1a8(s32, s32, s32, s32, s32, s32);

void func_ov07_0228BDC0(Obj0228BDC0 *o)
{
    s32 t;

    t = sub_0203d720((s16)o->in->id);
    sub_0203db84(0, t);
    t = sub_0203d720((s16)o->key);
    sub_0203db84(1, t);
    sub_0202c1a8(0x5f, 1, 0xb, 0xc, 6, 4);
}
