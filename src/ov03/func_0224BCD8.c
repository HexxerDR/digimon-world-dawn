#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

typedef struct { u16 a, b, c, d; } Hb0224BCD8;

extern void sub_0224bdf8(Hb0224BCD8 *);

void func_ov03_0224BCD8(Hb0224BCD8 *r)
{
    Hb0224BCD8 t;
    t.a = r->a;
    t.b = r->b;
    t.c = r->a + r->c;
    t.d = r->b + r->d;
    sub_0224bdf8(&t);
}
