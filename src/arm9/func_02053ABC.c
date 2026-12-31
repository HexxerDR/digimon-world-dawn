#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 w20;
} Obj02053ABC;

extern Obj02053ABC *sub_0208245c(void);
extern void sub_0203e534(void);
extern void sub_0202a610(s32);
extern void sub_0202e110(u16, s32, s32);
extern void sub_0202e1bc(u16, s32, s32);
extern void sub_022036c8(void);
extern void sub_020664ac(void);
extern void sub_0207ac0c(void);
extern void sub_0207ac30(void);
extern void sub_02060524(void);
extern void sub_021fee9c(void);
extern void sub_02200c94(void);
extern void sub_0224d8f8(void);
extern s32 sub_0224d928(void);
extern void sub_0202deac(void);
extern void sub_0202df54(void);
extern void sub_0204c19c(void);
extern void sub_0204c1b4(void);
extern void sub_0224d938(void);
extern s32 sub_0224db78(void);
extern void sub_02054854(u8);
extern void sub_0205488c(u8);
extern void sub_020548ac(u8);
extern void sub_02227e30(s32);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern u8 *sub_02228c70(void);
extern void sub_0203e8ec(s32, s16);
extern void sub_0205b32c(void);
extern s32 sub_0205b318(void);
extern void sub_022036f4(void);
extern void sub_0204c1cc(void);
extern void sub_0204c1e4(void);
extern void sub_0202e000(s32, s32, s32);
extern void sub_0202e088(s32, s32, s32);
extern void sub_020823d8(void *);
extern void sub_0203e548(void);
extern void sub_022034d0(void);
extern u8 g_arm9_0216C0F8[];

void func_arm9_02053ABC(void)
{
    Obj02053ABC *o;
    s32 r;
    u8 *q;

    o = sub_0208245c();
    if (o->w20 > 0) {
        o->w20--;
        return;
    }
    switch (o->state) {
    case 0:
        sub_0203e534();
        sub_0202a610(0);
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->w20 = 0x20;
        o->state = o->state + 1;
        break;
    case 1:
        sub_022036c8();
        sub_020664ac();
        o->state = o->state + 1;
        break;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        sub_021fee9c();
        sub_02200c94();
        o->state = o->state + 1;
        break;
    case 3:
        sub_0202a610(2);
        o->state = o->state + 1;
    case 4:
        sub_0224d8f8();
        o->state = o->state + 1;
        break;
    case 5:
        r = sub_0224d928();
        if (r == 1) {
            sub_0202deac();
            sub_0202df54();
            o->state = o->state + 1;
        } else if (r == 2) {
            o->state = 1000;
        }
        break;
    case 6:
        sub_0204c19c();
        sub_0204c1b4();
        sub_0224d938();
        o->state = o->state + 1;
        break;
    case 7:
        r = sub_0224db78();
        if (r == 1) {
            sub_02054854(0x4e);
            sub_0205488c(0x41);
            sub_020548ac(0xf);
            sub_0204c19c();
            sub_0204c1b4();
            sub_02227e30(0);
            o->state = o->state + 1;
        } else if (r == 2) {
            o->state = 1000;
        }
        break;
    case 8:
        r = g_arm9_0216C0F8[1];
        if (r == 1) {
            sub_0202de40();
            sub_0202de5c();
            q = sub_02228c70();
            if (q[0x74c1] == 1) {
                o->state = 6;
                return;
            }
            sub_0203e8ec(-0x7fe5, q[0x703d]);
            o->state = 1000;
        } else if (r == 2) {
            o->state = 1000;
        }
        break;
    case 1000:
        sub_0205b32c();
        sub_0204c19c();
        sub_0204c1b4();
        o->state = o->state + 1;
        break;
    case 1001:
        if (sub_0205b318() == 0) return;
        sub_0202de40();
        sub_0202de5c();
        sub_0202a610(1);
        sub_0202a610(0x13);
        sub_022036f4();
        sub_0204c1cc();
        sub_0204c1e4();
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        o->w20 = 0x20;
        o->state = 1002;
        break;
    case 1002:
        sub_0203e8ec(-0x7fee, 1);
        sub_020823d8(o);
        sub_0203e548();
        sub_022034d0();
        break;
    }
}
