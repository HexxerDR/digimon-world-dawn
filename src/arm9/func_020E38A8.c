#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 w20;
} Obj020E38A8;

extern Obj020E38A8 *sub_0208245c(void);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0202eb88(s32);
extern void sub_0204b62c(s32, s16, s16);
extern void sub_0204b64c(s32, s16, s16);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_020d3a8c(s32, s32, s32);
extern void sub_020d3aa4(s32);
extern s32 sub_0204ef08(s32, s32, s32);
extern void sub_020d2ee8(s32, s32, s32);
extern void sub_020d8ddc(s32, s32, s32);
extern void sub_020cc960(s32, s32, s32);
extern s32 sub_020ccba0(s32);
extern void sub_020d3ad4(s32, s32);
extern s32 sub_020d99ec(void);
extern void sub_020d9a2c(void);
extern void sub_020d3b34(void);
extern void sub_020cca80(s32, s32, s32);
extern void sub_020d2f58(void);
extern void sub_020d8ecc(void);
extern void sub_0204f25c(s32);
extern void sub_0204becc(s32);
extern void sub_020e0e30(s32);
extern s32 sub_020e0e80(void);
extern s32 sub_020d9a54(void);
extern s32 sub_0202eafc(s16);
extern void sub_020e3f80(s32);
extern s32 sub_020e3fd0(void);
extern u16 g_arm9_0213AA10[];
extern void sub_020823d8(void *);

void func_arm9_020E38A8(void)
{
    Obj020E38A8 *o;
    s32 i;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_0204becc(0x1c);
        sub_0202de40();
        sub_0202de5c();
        sub_0202eb88(0xb);
        {
            volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;
            *reg = *reg | 0x8000;
        }
        for (i = 0; i < 4; i++) {
            sub_0204b62c(i, 0, 0);
            sub_0204b64c(i, 0, 0);
        }
        sub_0204e82c(0, 1);
        sub_0204e848(0, 1);
        sub_020d3a8c(1, 0, 2);
        sub_020d3aa4(0);
        sub_0204ef08(2, -1, 0xf);
        o->state = 1;
        break;
    case 1:
        sub_020d2ee8(0, 0, 0);
        sub_020d8ddc(8, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 2;
        break;
    case 2:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        sub_020d3ad4(0x41, -1);
        o->state = 3;
        break;
    case 3:
        if (sub_020d99ec() != 0) {
            sub_020d9a2c();
            o->w20 = 0;
        }
        if (o->w20 > 0) {
            o->w20--;
            return;
        }
        sub_020d3b34();
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 4;
        break;
    case 4:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        sub_020d2f58();
        sub_020d8ecc();
        sub_0204f25c(2);
        sub_0202de40();
        sub_0202de5c();
        if (sub_020d99ec() == 0) {
            o->state = 100;
            return;
        }
        sub_020d9a2c();
        o->state = 400;
        break;
    case 100:
        sub_0204becc(0x1c);
        sub_020e0e30(1);
        o->state = 101;
        break;
    case 101:
        if (sub_020e0e80() == 0) return;
        if (sub_020d9a54() == 1) {
            o->state = 400;
        } else {
            o->state = 200;
        }
        break;
    case 200:
        sub_0204becc(0x1c);
        sub_020e3f80(sub_0202eafc(0xc48) != 1);
        o->state = 300;
        break;
    case 300:
        if (sub_020e3fd0() == 0) return;
        {
            u16 *p = g_arm9_0213AA10;
            p[4] = p[4] + 1;
            if (p[4] > 0x3e7) {
                p[4] = 0x3e7;
            }
        }
        o->state = 400;
        break;
    case 400:
        sub_020823d8(sub_0208245c());
        break;
    }
}
