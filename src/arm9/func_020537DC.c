#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 wait;
} O020537DC;

extern O020537DC *sub_0208245c(void);
extern s32 sub_0204cf44(void);
extern void sub_0203e534(void);
extern void sub_0202a610(s32);
extern void sub_0204bfa4(s32);
extern void sub_0202e110(s32, s32, s32);
extern void sub_0202e1bc(s32, s32, s32);
extern s32 sub_0204cf78(s32);
extern s32 sub_0204cf8c(s32);
extern void sub_0204c19c(void);
extern void sub_0204c1b4(void);
extern void sub_022036c8(void);
extern void sub_020664ac(void);
extern void sub_0207ac0c(void);
extern void sub_0207ac30(void);
extern void sub_02060524(void);
extern void sub_021fee9c(void);
extern void sub_02200c94(void);
extern void sub_02054074(void);
extern void sub_02227e30(s32);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern u8 *sub_02228c70(void);
extern void sub_0203e8ec(s32, s16);
extern u32 sub_0205487c(void);
extern void sub_0202ea00(s32);
extern void sub_022036f4(void);
extern void sub_02066d04(s32);
extern void sub_0202e000(s32, s32, s32);
extern void sub_0202e088(s32, s32, s32);
extern void sub_020823d8(void *);
extern void sub_0203e548(void);
extern void sub_022034d0(void);
extern void sub_02054914(u8);
extern u32 g_arm9_0216C148[];
extern u8 g_arm9_0216C0F8[];

void func_arm9_020537DC(void)
{
    O020537DC *o;
    u8 *q;
    u32 i;
    u32 f;

    o = sub_0208245c();
    if (o->wait > 0) {
        o->wait = o->wait - 1;
        return;
    }
    switch (o->state) {
    case 0:
        if (sub_0204cf44() == 0) {
            sub_0203e534();
            sub_0202a610(0);
            sub_0204bfa4(0x23);
            sub_0202e110(0x7fff, 0, 4);
            sub_0202e1bc(0x7fff, 0, 4);
            o->state = o->state + 1;
        }
        return;
    case 1:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        sub_0204c19c();
        sub_0204c1b4();
        sub_022036c8();
        sub_020664ac();
        o->state = o->state + 1;
        return;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        sub_021fee9c();
        sub_02200c94();
        i = 0;
        do {
            g_arm9_0216C148[i] = 0;
            i = (i + 1) & 0xff;
        } while (i < 6);
        g_arm9_0216C0F8[0] = 0;
        sub_02054074();
        o->state = o->state + 1;
        return;
    case 3:
        sub_0202a610(2);
        o->state = o->state + 1;
    case 4:
        sub_02227e30(0);
        o->state = o->state + 1;
        return;
    case 5:
        if (g_arm9_0216C0F8[1] != 0) {
            o->state = 10;
        }
        return;
    case 10:
        sub_0202de40();
        sub_0202de5c();
        q = sub_02228c70();
        sub_0203e8ec(0xffff801b, q[0x703d]);
        f = 0;
        if (q[0x703d] == 1 && ((sub_0205487c() & 0x20) == 0 ? 1 : f)) {
            sub_0202ea00(0xc25);
            sub_0202ea00(0xc2c);
            sub_0202ea00(0xc2d);
            sub_0202ea00(0xc21);
            f = 1;
        }
        sub_0202a610(1);
        sub_0202a610(0x13);
        sub_022036f4();
        if (f == 0 && ((sub_0205487c() & 0x80) != 0 ? 1 : 0)) {
            sub_0204c1b4();
        } else {
            if (f == 1) {
                sub_02066d04(3);
                sub_02066d04(2);
                sub_02066d04(1);
            }
            sub_0202e000(0, 0, 4);
            sub_0202e088(0, 0, 4);
            o->wait = 0x20;
        }
        o->state = 1000;
        return;
    case 1000:
        sub_0203e8ec(0xffff8012, 1);
        sub_020823d8(o);
        sub_0203e548();
        sub_022034d0();
        sub_02054914(0);
        return;
    }
}
