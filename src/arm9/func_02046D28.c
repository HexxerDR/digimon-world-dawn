#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    u8 pad24[0x68 - 0x24];
    s16 h68;
} S2046D28;

extern S2046D28 *sub_0208245c(void);
extern void sub_0202e110(s32, s32, s32);
extern void sub_0202e1bc(s32, s32, s32);
extern s32 func_arm9_0204CF78(s32);
extern s32 func_arm9_0204CF8C(s32);
extern void sub_022036c8(void);
extern void sub_020664ac(void);
extern void sub_0207ac0c(void);
extern void sub_0207ac30(void);
extern void sub_02060524(void);
extern void sub_021fee9c(void);
extern void sub_02200c94(void);
extern void sub_0203e534(void);
extern void sub_020e8b70(s32);
extern s32 sub_020e8bcc(void);
extern void sub_0203e50c(void);
extern void sub_022036f4(void);
extern void sub_0202e000(s32, s32, s32);
extern void sub_0202e088(s32, s32, s32);
extern void sub_0203e548(void);
extern void func_arm9_022034D0(void);
extern void sub_0203e8ec(s32, s16);
extern void func_arm9_020823D8(S2046D28 *);

void func_arm9_02046D28(void)
{
    S2046D28 *o = sub_0208245c();

    if (o->w20 > 0) {
        o->w20 = o->w20 - 1;
        return;
    }
    switch (o->w1c) {
    case 0:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->w20 = 0x20;
        o->w1c = o->w1c + 1;
        break;
    case 1:
        if (func_arm9_0204CF78(-1) == 1) return;
        if (func_arm9_0204CF8C(-1) == 1) return;
        sub_022036c8();
        sub_020664ac();
        o->w1c = o->w1c + 1;
        break;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        sub_021fee9c();
        sub_02200c94();
        o->w1c = o->w1c + 1;
        break;
    case 3:
        sub_0203e534();
        sub_020e8b70(o->h68 == 0);
        o->w1c = 500;
        break;
    case 500:
        if (sub_020e8bcc() != 0) {
            o->w1c = 10000;
        }
        break;
    case 10000:
        sub_0203e50c();
        o->w1c = o->w1c + 1;
        break;
    case 10001:
        sub_022036f4();
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        o->w20 = 0x20;
        o->w1c = o->w1c + 1;
        break;
    case 10002:
        sub_0203e548();
        func_arm9_022034D0();
        sub_0203e8ec(0xffff8012, 1);
        func_arm9_020823D8(o);
        break;
    }
}
