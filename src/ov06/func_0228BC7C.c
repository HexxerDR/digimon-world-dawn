#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad[0x58]; s32 a; s32 b; s32 c; } Obj0228BC7C;
extern Obj0228BC7C *sub_0228bbbc(void);
extern void sub_0228c278(void);

void func_ov06_0228BC7C(s32 a, s32 b, s32 c)
{
    Obj0228BC7C *o = sub_0228bbbc();
    if (o->a == a && o->b == b && o->c == c) {
        return;
    }
    o->a = a;
    o->b = b;
    o->c = c;
    sub_0228c278();
}
