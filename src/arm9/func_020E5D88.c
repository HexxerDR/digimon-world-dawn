#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
} S20E5D88;

extern S20E5D88 *sub_0208245c(void);
extern void func_arm9_0204BECC(s32);
extern void sub_020d2ee8(s32, s32, s32);
extern void sub_020e5fb8(void);
extern s32 sub_0207aaa8(u16, s32, s32, u16, u16);
extern void sub_0207D260(s32, u16);
extern void sub_0207d320(s32, u16);
extern void sub_0207c034(s32, s16, s32);
extern void sub_020cc960(s32, s32, s32);
extern s32 sub_020ccba0(s32);
extern s32 sub_020e6080(void);
extern void sub_020cca80(s32, s32, s32);
extern void sub_020e6044(void);
extern void sub_020d2f58(void);
extern void sub_0207ad14(s32);
extern void func_arm9_0204BF00(void);
extern s32 sub_020e6064(void);
extern s32 sub_020d2f78(void);
extern s32 sub_0204bf88(void);
extern void sub_020823d8(S20E5D88 *);

void func_arm9_020E5D88(void)
{
    S20E5D88 *o = sub_0208245c();
    s32 v;

    switch (o->w1c) {
    case 0:
        func_arm9_0204BECC(0x1e);
        sub_020d2ee8(7, 0, 0);
        sub_020e5fb8();
        v = sub_0207aaa8(0x653, 0x80, 0xa8, 0, 0);
        o->w20 = v;
        sub_0207D260(v, 0);
        sub_0207d320(o->w20, 0);
        sub_0207c034(o->w20, 0, -1);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->w1c = 10;
        break;
    case 10:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        o->w1c = 20;
    case 20:
        if (sub_020e6080() == 0) return;
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->w1c = 30;
        break;
    case 30:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        sub_020e6044();
        sub_020d2f58();
        if (o->w20 >= 0) {
            sub_0207ad14(o->w20);
            o->w20 = -1;
        }
        func_arm9_0204BF00();
        o->w1c = 40;
        break;
    case 40:
        if (sub_020e6064() == 0) return;
        if (sub_020d2f78() == 0) return;
        if (sub_0204bf88() != -1) return;
        sub_020823d8(sub_0208245c());
        break;
    case 50:
        break;
    }
}
