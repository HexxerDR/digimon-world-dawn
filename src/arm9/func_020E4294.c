#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 cnt;
    s32 w24;
    s32 w28;
} Obj020E4294;

extern Obj020E4294 *sub_0208245c(void);
extern s32 sub_020d99ec(void);
extern void sub_020d9a2c(void);
extern void sub_020d3b34(void);
extern void sub_020d2ee8(s32, s32, s32);
extern void sub_020cc960(s32, s32, s32);
extern s32 sub_020ccba0(s32);
extern s32 sub_020d9a74(void);
extern u8 *func_arm9_020D9B24(void);
extern void sub_0203DB84(s16, u8 *);
extern void sub_020d3ad4(s32, s32);
extern s32 sub_020d3b28(void);
extern s32 sub_020d9a90(void);
extern void sub_020d9a84(s32, s32, s32);
extern void sub_020cca80(s32, s32, s32);
extern void sub_020d2f58(void);
extern s32 sub_020d2f78(void);
extern void sub_020823e8(s32);
extern s32 g_arm9_021FA8C4;

void func_arm9_020E4294(void)
{
    Obj020E4294 *o;

    o = sub_0208245c();
    if (o->state < 500) {
        if (sub_020d99ec() != 0) {
            sub_020d9a2c();
            sub_020d3b34();
            o->state = 500;
        }
    }
    switch (o->state) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 1;
        break;
    case 1:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        if (sub_020d9a74() != 0) {
            o->state = 100;
        }
        break;
    case 100:
        sub_0203DB84(0, func_arm9_020D9B24() + 4);
        sub_020d3ad4(0x46, -1);
        o->state = 101;
        break;
    case 101:
        if (sub_020d3b28() == 1) return;
        if (sub_020d9a90() != 1) {
            o->state = 200;
        }
        break;
    case 200:
        sub_020d9a84(o->w24, 0x3d6c, 1);
        o->state = 201;
        break;
    case 201:
        if (sub_020d9a90() != 1) {
            o->state = 202;
        }
        break;
    case 202:
        if (o->w28 == 0) return;
        sub_020d3b34();
        o->state = 300;
        break;
    case 300:
        sub_020d3ad4(0x47, -1);
        o->cnt = 300;
        o->state = 301;
        break;
    case 301:
        if (o->cnt > 0) {
            o->cnt--;
            return;
        }
        sub_020d3b34();
        o->state = 500;
        break;
    case 500:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 501;
        break;
    case 501:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        sub_020d2f58();
        o->state = 502;
        break;
    case 502:
        if (sub_020d2f78() == 0) return;
        sub_020823e8(g_arm9_021FA8C4);
        break;
    }
}
