#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    u8 b1c;
    u8 b1d;
    u8 pad1e[3];
    u8 b21;
    u8 b22;
    u8 b23;
    u8 pad24[5];
    u8 b29;
    u8 b2a;
    u8 b2b;
    u8 b2c;
    u8 b2d;
    u8 b2e;
    u8 pad2f;
    u16 a30[0x14];
    u16 *p58;
    u16 a5c[1];
} Obj02056C7C;

extern u8 g_arm9_02056E24[];
extern Obj02056C7C *sub_02082320(void *, s32);
extern u8 sub_02058868(void);
extern s32 sub_02058830(void);
extern u8 sub_020588b4(void);
extern u8 sub_020588c4(void);
extern u8 sub_02058878(void);
extern u16 *sub_02058888(void);
extern void sub_02058b74(void);

void func_arm9_02056C7C(void)
{
    Obj02056C7C *o;
    u16 *p;
    s32 i;

    o = sub_02082320(g_arm9_02056E24, 0x118);
    o->b2a = 0;
    o->b21 = sub_02058868();
    { s32 t = sub_02058830(); if (t == 0) { o->b1c = 0; } else { o->b1c = 1; } }
    o->b22 = sub_020588b4();
    o->b23 = sub_020588c4();
    o->b2c = sub_02058878();
    p = sub_02058888();
    o->p58 = p;
    if (p == 0) {
        o->p58 = o->a5c;
        o->a5c[0] = 0xffff;
    } else if (o->b21 <= 3) {
        for (i = 0; i < o->b2c; i++) {
            o->a5c[i] = p[i];
            p = o->p58;
            if (p[i] == 0xffff) {
                break;
            }
        }
        o->b2a = i;
    }
    if (o->b21 <= 4) {
        for (i = 0; i < o->b2c; i++) {
            if (o->p58[i] == 0xffff) {
                break;
            }
        }
        o->b2a = i;
    }
    p = o->p58;
    i = 0;
    while (p[i] != 0xffff) {
        i++;
    }
    if (i < o->b2c) {
        do {
            o->p58[i] = 0xffff;
            i++;
        } while (i < o->b2c);
    }
    o->b1d = 0;
    o->b29 = 2;
    o->b2b = 0;
    o->b2e = 0;
    o->b2d = 0;
    i = 0;
    do {
        o->a30[i] = 0xff;
        i++;
    } while (i < 0x14);
    sub_02058b74();
}
