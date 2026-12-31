#include "types.h"
#include "ov06_s.h"

typedef struct { s32 f0; s32 f4; struct { s32 a; s32 b; } e[8]; s32 f48; } Inner0228E680;
typedef struct { u8 pad0[0x24]; u32 flags; u8 pad28[0x58]; Inner0228E680 *p; } Obj0228E680;
extern void sub_020d113c(s32, s32);

void func_ov06_0228E680(Obj0228E680 *o)
{
    Inner0228E680 *s = o->p;
    if (s->f0 != 0) {
        s32 i = 0;
        for (; i < s->f48; i++) {
            if (s->e[i].a != -1) {
                sub_020d113c((o->flags & 1) == 0, s->e[i].a);
                o->p->e[i].a = -1;
            }
            if (o->p->e[i].b != -1) {
                sub_020d113c((o->flags & 1) == 0, o->p->e[i].b);
                o->p->e[i].b = -1;
            }
            s = o->p;
        }
        s->f0 = 0;
        o->p->f4 = 0;
    }
}
