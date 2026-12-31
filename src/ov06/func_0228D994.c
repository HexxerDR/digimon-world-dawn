#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x24]; u32 f24; u32 f28; s16 f2c; s16 f2e; u8 pad30[0xc]; s16 f3c; s16 f3e; } S0228D994;
extern void sub_0202de5c(void);
extern void sub_0202de40(void);
extern void sub_0202eb88(s32);
extern void sub_0204b64c(s32, s16, s16);
extern void sub_0204b62c(s32, s16, s16);
extern void func_022007AC(void);
extern void func_02200754(void);
extern void sub_020603f0(void);
extern void sub_020603a0(void);
extern void func_022009DC(u16, s32, s32);
extern void func_02200808(u16, s32, s32);
extern void func_022034D0(void);
extern void func_022033B0(void);
extern void func_022039EC(s32, s32, s32);
extern void func_02203818(s32, s32, s32);
extern void sub_0207edac(s32, s32, u16 *, u16 *);
extern void sub_0207ed64(s32, s32, u16 *, u16 *);
extern s32 sub_02082090(u16);
extern void sub_020d131c(s32, s16, s16, s32);

void func_ov06_0228D994(S0228D994 *o)
{
    u16 x;
    u16 y;
    if (o->f24 & 1) {
        sub_0202de5c();
        sub_0202eb88(2);
        sub_0204b64c(0, 0, 0);
        sub_0204b64c(1, 0, 0);
        sub_0204b64c(2, 0, 0);
        sub_0204b64c(3, 0, 0);
        func_022007AC();
        sub_020603f0();
        func_022009DC(o->f28, 0, 0);
        func_022034D0();
        func_022039EC(o->f3c, o->f3e, -1);
        sub_0207edac(0, 0, &x, &y);
    } else {
        sub_0202de40();
        sub_0202eb88(1);
        sub_0204b62c(0, 0, 0);
        sub_0204b62c(1, 0, 0);
        sub_0204b62c(2, 0, 0);
        sub_0204b62c(3, 0, 0);
        func_02200754();
        sub_020603a0();
        func_02200808(o->f28, 0, 0);
        func_022033B0();
        func_02203818(o->f3c, o->f3e, -1);
        sub_0207ed64(0, 0, &x, &y);
    }
    o->f2c = x * 8 - 0x100;
    o->f2e = y * 8 - 0xc0;
    o->f3c = sub_02082090(o->f2c);
    o->f3e = sub_02082090(o->f2e);
    if (o->f3c > o->f2c) {
        o->f3c = o->f2c;
    } else if (o->f3c < 0) {
        o->f3c = 0;
    }
    if (o->f3e > o->f2e) {
        o->f3e = o->f2e;
    } else if (o->f3e < 0) {
        o->f3e = 0;
    }
    sub_020d131c((o->f24 & 1) == 0, o->f3c, o->f3e, -1);
}
