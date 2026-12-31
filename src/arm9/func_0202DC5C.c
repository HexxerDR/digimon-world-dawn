#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u16 a, b, c, d;
} Q4;

typedef struct {
    u8 pad0[0x24];
    u16 h24;
    u8 pad26[0x19];
    s8 b3f;
    u8 pad40[2];
    u8 b42;
    u8 b43;
    u8 pad44[2];
    s16 h46;
    u16 h48;
} Obj0202DC5C;

extern s32 g_arm9_021699F0;
extern u32 sub_02080abc(void);
extern Obj0202DC5C *func_arm9_02082478(s32);
extern s16 *sub_0204fbdc(u8);
extern s32 sub_020824b8(s32);
extern s32 sub_0202b828(s32);
extern void sub_0204bfa4(s32);
extern void sub_0204ffe4(u8, s8, Q4, s32, s32);
extern void sub_0202db0c(Obj0202DC5C *);
extern void sub_0204ff40(u8);

void func_arm9_0202DC5C(s32 a, s32 b, s32 c)
{
    u32 f;
    Obj0202DC5C *o;
    Q4 q;

    f = sub_02080abc();
    o = func_arm9_02082478(g_arm9_021699F0);
    sub_0204fbdc(o->b42);
    sub_0204fbdc(o->b43);
    if (sub_0202b828(sub_020824b8(c)) == 1 || (f & 1) != 0) {
        sub_0204bfa4(1);
        o->h48 = b;
    }
    if ((o->h24 & 1) == 0 && (f & 2) != 0) {
        sub_0204bfa4(3);
        o->h48 = 0x270f;
    }
    if (a != b) {
        return;
    }
    o->h46 = a;
    if ((o->h24 & 8) != 0) {
        return;
    }
    if (o->h46 == 0) {
        q.a = 0;
        q.b = 10;
    } else {
        q.a = 0;
        q.b = 0x12;
    }
    q.c = 0x1a;
    q.d = 6;
    sub_0204ffe4(o->b42, o->b3f, q, 0, 0);
    if (o->h46 == 1) {
        q.a = 0;
        q.b = 10;
    } else {
        q.a = 0;
        q.b = 0x12;
    }
    q.c = 0x1a;
    q.d = 6;
    sub_0204ffe4(o->b43, o->b3f, q, 0, 0);
    sub_0202db0c(o);
    sub_0204ff40(o->b42);
    sub_0204ff40(o->b43);
}
