#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad1[2];
    s16 h6;
} Spr022993BC;

typedef struct {
    u8 pad0[8];
    s16 h8;
    s16 ha;
} Sel022993BC;

typedef struct {
    u8 pad0[0x33c];
    s32 w33c;
} Sub022993BC;

typedef struct {
    u8 pad0[0x24];
    Sub022993BC *sub;
    u8 pad1[0x38 - 0x28];
    Sel022993BC *src;
    Sel022993BC *sel;
    u8 pad2[0x60 - 0x40];
    s32 w60;
} Obj022993BC;

extern const s16 g_022A44C0[];

void func_022994D8(void);
s32 sub_0207a944(u16, s16, s16, s32, u16);
Spr022993BC *sub_0207c2f4(s32);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s32, s32, s32, s32, s32, s32);

void func_ov07_022993BC(Obj022993BC *o)
{
    s32 i;
    Spr022993BC *s;
    s32 id;

    id = o->src->h8;
    o->sub->w33c = sub_0207a944(0x205, g_022A44C0[id * 4], g_022A44C0[id * 4 + 1], 7, 0);
    s = sub_0207c2f4(o->sub->w33c);
    o->sel->ha = 0;
    o->sel->h8 = o->sel->ha;
    o->w60 = func_0202A7C4(0x30, o->sel->h8, func_022994D8);
    for (i = 0; i < 3; i++) {
        func_0202B93C(s->h2, s->h6 + i * 0x10 + 0x18, 0x50, 0x10, 0, o->w60);
    }
}

