#include "types.h"
#include "ov07_oc.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Src02295CBC;

typedef struct {
    s32 r[3];
} Sub02295CBC;

typedef struct {
    u8 pad[0x24];
    s32 *q;
} Obj02295CBC;

void func_ov07_02295CBC(Obj02295CBC *o)
{
    Src02295CBC *s;
    s = (Src02295CBC *)func_0205ADF0(0x59);
    o->q[0] = func_02081F10(o->q + 3, s->a);
    o->q[1] = func_02081E68(o->q + 4, s->b);
    o->q[2] = func_02081FB8(o->q + 5, s->c);
    s = (Src02295CBC *)func_0205ADF0(0x59);
    o->q[6] = func_02081F10(o->q + 9, s->a);
    o->q[7] = func_02081E68(o->q + 10, s->b);
    o->q[8] = func_02081FB8(o->q + 11, s->c);
    s = (Src02295CBC *)func_0205ADF0(0x60);
    o->q[12] = func_02081F10(o->q + 15, s->a);
    o->q[13] = func_02081E68(o->q + 16, s->b);
    o->q[14] = func_02081FB8(o->q + 17, s->c);
    s = (Src02295CBC *)func_0205ADF0(2);
    o->q[18] = func_02081F10(o->q + 21, s->a);
    o->q[19] = func_02081E68(o->q + 22, s->b);
    o->q[20] = func_02081FB8(o->q + 23, s->c);
}
