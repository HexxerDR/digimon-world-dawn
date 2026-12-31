#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    u8 pad24[0x68 - 0x24];
    s16 h68;
} S2047A04;

extern void (*g_arm9_0211DAB4[])(void);
extern s32 (*g_arm9_0211DACC[])(void);
extern S2047A04 *sub_0208245c(void);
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
extern void sub_0204c19c(void);
extern void sub_0204c1b4(void);
extern void sub_0203e50c(void);
extern void sub_0202eb88(s32);
extern void sub_022036f4(void);
extern s32 sub_0202eafc(s32);
extern void sub_0202e000(s32, s32, s32);
extern void sub_0202e088(s32, s32, s32);
extern void sub_0204c114(void);
extern void sub_0204c158(void);
extern void func_arm9_022034D0(void);
extern void sub_0203e8ec(s32, s16);
extern void func_arm9_020823D8(S2047A04 *);

void func_arm9_02047A04(void)
{
    S2047A04 *o = sub_0208245c();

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
        sub_022036c8();
        sub_020664ac();
        o->w1c = o->w1c + 1;
        break;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02061c68();
        sub_02061c88();
        sub_02060524();
        sub_021fee9c();
        sub_02200c94();
        o->w1c = o->w1c + 1;
        break;
    case 3:
        g_arm9_0211DAB4[o->h68]();
        o->w1c = 300;
        break;
    case 300:
        if (g_arm9_0211DACC[o->h68]() == 0) return;
        sub_0204c19c();
        sub_0204c1b4();
        o->w1c = 10000;
        break;
    case 10000:
        sub_0203e50c();
        o->w1c = o->w1c + 1;
        break;
    case 10001:
        sub_0202eb88(1);
        sub_0202eb88(2);
        sub_022036f4();
        if (sub_0202eafc(0xc39) == 0) {
            sub_0202e000(0, 0, 4);
            sub_0202e088(0, 0, 4);
        } else {
            sub_0204c114();
            sub_0204c158();
        }
        o->w20 = 0x20;
        o->w1c = o->w1c + 1;
        break;
    case 10002:
        func_arm9_022034D0();
        sub_0203e8ec(0xffff8012, 1);
        func_arm9_020823D8(o);
        break;
    }
}
