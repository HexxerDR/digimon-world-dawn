#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x18];
    u16 h18;
    u8 pad1[0x30 - 0x1a];
    s32 h30;
    u8 pad2[0x50 - 0x34];
    u32 flags;
} Obj0229C664;

typedef struct {
    u8 pad0[2];
    s16 x2;
    s16 x4;
} Ent0229C664;

s32 sub_020306dc(s32);
Ent0229C664 *sub_0208020c(u16);
void func_021FCD24(u16, s32, s32, s32, s32, s32, s32, s32, s32, u16, s32, s32);
void func_021FEC18(s32, s32, s32);

void func_ov07_0229C664(Obj0229C664 *o)
{
    if (o->flags & 1) {
        s32 id;
        Ent0229C664 *e;
        o->flags &= ~1;
        id = sub_020306dc(o->h30);
        e = sub_0208020c(id);
        func_021FCD24(id, e->x2 + 0xc0, e->x4 + e->x4 / 2 + 0xa6, 0, 0, 0, 0, 0, 5, o->h18, 1, 0x40);
    }
    func_021FEC18(0, 3, 0x40);
}
