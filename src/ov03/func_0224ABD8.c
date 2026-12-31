#include "types.h"
#include "ov03_h.h"

typedef struct Ent {
    u16 a;
    u8 b;
    u8 c;
} Ent;

Ent *sub_0224bb48(s32, s32);

Ent *func_ov03_0224ABD8(s32 n)
{
    Ent *p = sub_0224bb48((n + 1) * 4 + 8, 4);
    p->a = n + 1;
    p->b = 0;
    p->c = 0;
    return p;
}
