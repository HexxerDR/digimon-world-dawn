#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 wait;
} O020450BC;

extern O020450BC *sub_0208245c(void);
extern void sub_0202e110(s32, s32, s32);
extern void sub_0202e1bc(s32, s32, s32);
extern void sub_022036c8(void);
extern void sub_020664ac(void);
extern void sub_0207ac0c(void);
extern void sub_0207ac30(void);
extern void sub_02061c68(void);
extern void sub_02061c88(void);
extern void sub_02060524(void);
extern void sub_021fee9c(void);
extern void sub_02200c94(void);
extern void sub_020d1470(void);
extern s32 sub_020d14bc(void);
extern void sub_0203e50c(void);
extern void sub_0202eb88(s32);
extern void sub_022036f4(void);
extern void sub_0202e088(s32, s32, s32);
extern void sub_022034d0(void);
extern void sub_0203e8ec(s32, s16);
extern void sub_020823d8(void *);

void func_arm9_020450BC(void)
{
    O020450BC *o;

    o = sub_0208245c();
    if (o->wait > 0) {
        o->wait = o->wait - 1;
        return;
    }
    switch (o->state) {
    case 0:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->wait = 0x20;
        o->state = o->state + 1;
        return;
    case 1:
        sub_022036c8();
        sub_020664ac();
        o->state = o->state + 1;
        return;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02061c68();
        sub_02061c88();
        sub_02060524();
        sub_021fee9c();
        sub_02200c94();
        o->state = o->state + 1;
        return;
    case 3:
        sub_020d1470();
        o->state = o->state + 1;
        return;
    case 4:
        if (sub_020d14bc() == 1) {
            o->state = 0x2710;
        }
        return;
    case 0x2710:
        sub_0203e50c();
        o->state = o->state + 1;
        return;
    case 0x2711:
        sub_0202eb88(2);
        sub_022036f4();
        sub_0202e088(0, 0, 4);
        o->wait = 0x20;
        o->state = o->state + 1;
        return;
    case 0x2712:
        sub_022034d0();
        sub_0203e8ec(0xffff8012, 1);
        sub_020823d8(o);
        return;
    }
}
