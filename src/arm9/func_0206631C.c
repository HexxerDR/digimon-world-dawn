#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 *w0;
    u8 pad4[0x40];
    u16 h44;
    u16 h46;
    s16 h48;
    s16 h4a;
} O0206631C;

typedef struct {
    u8 pad[0x8c];
    u16 h8c;
} P0206631C;

extern void sub_0207df98(void *, s32, s32, u16);
extern void sub_0207e050(void *, s32, s32, u16);
extern void sub_0204cba0(u16, u16, s32);

void func_arm9_0206631C(s32 unused, O0206631C *o)
{
    P0206631C *q = (P0206631C *)o->w0;
    func_arm9_0201A0E8((s32)o + 0x24, (s32)o + 4, 0x20);
    if (o->h4a > 0) {
        sub_0207df98(&o->h46, 0, 0, o->h44);
        sub_0207df98((u8 *)o + 0x24, 0, 0xf, o->h46);
    } else {
        sub_0207e050(&o->h46, 0, 0, o->h44);
        sub_0207df98((u8 *)o + 0x24, 0, 0xf, o->h46);
    }
    sub_0204cba0(q->h8c * 16 + 0xa00, 0x10, (s32)o + 0x24);
    o->h48 = o->h48 + o->h4a;
    if (o->h48 >= 0x10 || o->h48 <= 0) {
        o->h4a *= -1;
    }
}
