#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
} O020D9D34;

extern u8 g_arm9_021F81D0[];
extern O020D9D34 *sub_0208245c(void);
extern s32 sub_0204cd5c(s32, s32, u16, s16, s16);
extern s32 sub_0204cdb4(s32, s32, u16, s16, s16);
extern void sub_022036c8(void);
extern void sub_020664ac(void);
extern void sub_0207ac0c(void);
extern void sub_0207ac30(void);
extern void sub_02060524(void);
extern void sub_021fee9c(void);
extern void sub_02200c94(void);
extern void sub_0202a610(s32);
extern void sub_020d9fa8(void);
extern void sub_020da05c(void);
extern void sub_020da1c4(void);
extern void sub_020da110(void);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_022036f4(void);
extern void sub_0202e000(s32, s32, s32);
extern void sub_0202e088(s32, s32, s32);
extern s32 sub_0204cf44(void);
extern void func_arm9_022034D0(void);
extern void func_arm9_020823D8(O020D9D34 *);
extern void sub_0203e8ec(s32, s16);

void func_arm9_020D9D34(void)
{
    O020D9D34 *o;

    o = sub_0208245c();
    if (o->w20 > 0) {
        o->w20 = o->w20 - 1;
        return;
    }
    switch (o->w1c) {
    case 0:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x800, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x800, 0, 0, 4);
        g_arm9_021F81D0[1] = 0;
        o->w20 = 0x20;
        o->w1c = o->w1c + 1;
        return;
    case 1:
        sub_022036c8();
        sub_020664ac();
        o->w1c = o->w1c + 1;
        return;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        sub_021fee9c();
        sub_02200c94();
        o->w1c = o->w1c + 1;
        return;
    case 3:
        sub_0202a610(7);
        if (g_arm9_021F81D0[0] < 2) {
            sub_020d9fa8();
        } else if (g_arm9_021F81D0[0] < 10) {
            sub_020da05c();
        } else if (g_arm9_021F81D0[0] < 0x12) {
            sub_020da1c4();
        } else if (g_arm9_021F81D0[0] <= 0x1a) {
            sub_020da110();
        }
        o->w1c = o->w1c + 1;
        return;
    case 4:
        if (g_arm9_021F81D0[1] != 1) {
            return;
        }
        sub_0202a610(1);
        sub_0202a610(3);
        sub_0202de40();
        sub_0202de5c();
        sub_022036f4();
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        o->w1c = o->w1c + 1;
        return;
    case 5:
        if (sub_0204cf44() != 0) {
            return;
        }
        func_arm9_022034D0();
        func_arm9_020823D8(o);
        g_arm9_021F81D0[1] = 2;
        g_arm9_021F81D0[0] = 0;
        sub_0203e8ec(-0x7fee, 1);
        break;
    }
}
