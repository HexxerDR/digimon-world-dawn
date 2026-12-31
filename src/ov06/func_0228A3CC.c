#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x30]; s32 f30; s32 f34; s32 f38; s32 f3c; } Obj0228A3CC;
extern Obj0228A3CC *sub_0228a2b0(void);
extern void sub_0228a8b0(Obj0228A3CC *, s32);
extern void sub_0228aa50(Obj0228A3CC *);

void func_ov06_0228A3CC(s32 a, s32 b, s32 c, s32 d)
{
    Obj0228A3CC *o = sub_0228a2b0();
    if (o->f38 != 0 || o->f3c != 0) {
        if (o->f34 == b && o->f30 == a && o->f38 == c) {
            return;
        }
    }
    o->f30 = a;
    o->f34 = b;
    o->f38 = c;
    o->f3c = d;
    sub_0228a8b0(o, a);
    sub_0228aa50(o);
}
