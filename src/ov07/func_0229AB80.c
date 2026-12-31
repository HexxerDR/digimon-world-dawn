#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[4];
    s32 w4;
} Hd0229AB80;

typedef struct {
    u8 pad0[0x1c4];
    Hd0229AB80 *h;
} Sub0229AB80;

typedef struct {
    u8 pad0[0x24];
    Sub0229AB80 *sub;
    u8 pad1[0x85 - 0x28];
    u8 b85;
    u8 b86;
} Obj0229AB80;

typedef struct {
    u8 pad0[2];
    s16 x;
    s16 y;
} Spr0229AB80;

void func_021FD8BC(s32, s32, s32);
s32 sub_020306dc(s32);
Spr0229AB80 *sub_0208020c(u16);
void func_021FC7D0(u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_021FD8F4(s32, s32, s32);
void func_021FEC18(s32, s32, s32);

void func_ov07_0229AB80(Obj0229AB80 *o)
{
    s32 id;
    Spr0229AB80 *s;

    if (o->b86 != 0) {
        func_021FD8BC(0, 0x10, 0x40);
        return;
    }
    if (o->b85 == 1) {
        o->b85 = 0;
        if (o->sub->h != 0) {
            id = sub_020306dc(o->sub->h->w4);
            s = sub_0208020c(id);
            func_021FC7D0(id, s->x + 0xb8, s->y + s->y / 2 + 0xa8, 0, 0, 0, 0, 0, 0x40);
            func_021FD8F4(0, 0x10, 0x40);
            func_021FEC18(0, 3, 0x40);
        }
    }
    if (o->sub->h != 0) {
        func_021FD8F4(0, 0x10, 0x40);
        return;
    }
    func_021FD8BC(0, 0x10, 0x40);
}
