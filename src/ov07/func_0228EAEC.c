#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
    u8 pad1[0x28 - 0x16];
} Ent0228EAEC;

typedef struct {
    u8 pad0[0x884];
    Ent0228EAEC e[3];
} Sub0228EAEC;

typedef struct {
    u8 pad0[0x1c];
    Sub0228EAEC *sub;
    u8 pad1[0x55 - 0x20];
    u8 b55;
} Obj0228EAEC;

void func_02051BC4(void *);
void func_0201A154(void *, s32, s32);
void func_0204FE74(u8, s32, s32, s32, s32, s32);
void func_0204FF40(u8);

void func_ov07_0228EAEC(Obj0228EAEC *o)
{
    if (o->sub->e[0].h12 != 0 && o->sub->e[0].h14 != 0) {
        func_02051BC4(&o->sub->e[0]);
        func_0201A154(&o->sub->e[0], 0, 0x28);
    }
    if (o->sub->e[1].h12 != 0 && o->sub->e[1].h14 != 0) {
        func_02051BC4(&o->sub->e[1]);
        func_0201A154(&o->sub->e[1], 0, 0x28);
    }
    if (o->sub->e[2].h12 != 0 && o->sub->e[2].h14 != 0) {
        func_02051BC4(&o->sub->e[2]);
        func_0201A154(&o->sub->e[2], 0, 0x28);
    }
    func_0204FE74(o->b55, 1, 7, 0xd, 8, 0);
    func_0204FF40(o->b55);
}
