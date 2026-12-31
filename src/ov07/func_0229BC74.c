#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x20];
    s32 w20;
    u8 pad1[0x30 - 0x24];
    s32 w30;
    u8 pad2[0x48 - 0x34];
    s32 w48;
    u8 pad3[0x4e - 0x4c];
    s16 h4e;
} Obj0229BC74;

typedef struct {
    u8 pad0[0x28];
    u8 b[4];
} Ent0229BC74;

void func_0229BDD4(void);
Ent0229BC74 *func_02032BA4(s32);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s16, s16, s16, s16, s32, s32);
s32 func_02082478(s32);
void func_0204C8AC(s32, s16, s16);
void sub_0207c034(s32, s32, s32);

void func_ov07_0229BC74(Obj0229BC74 *o)
{
    Ent0229BC74 *e;

    e = func_02032BA4(o->w30);
    o->h4e = 0;
    o->w48 = func_0202A7C4(0x30, 0, func_0229BDD4);
    if (e->b[0] != 0xff) {
        func_0202B93C(0x90, 0x28, 0x78, 0x10, 0, o->w48);
    }
    if (e->b[1] != 0xff) {
        func_0202B93C(0x90, 0x38, 0x78, 0x10, 0, o->w48);
    }
    if (e->b[2] != 0xff) {
        func_0202B93C(0x90, 0x48, 0x78, 0x10, 0, o->w48);
    }
    if (e->b[3] != 0xff) {
        func_0202B93C(0x90, 0x58, 0x78, 0x10, 0, o->w48);
    }
    func_02082478(o->w48);
    func_0204C8AC(o->h4e + 0x37, 1, 8);
    sub_0207c034(o->w20, 2, -1);
}
