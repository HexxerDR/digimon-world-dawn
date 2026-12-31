#include "types.h"

typedef struct {
    u8 pad0[0x4c];
    s32 h4c;
    s32 h50;
} Sub1C_396C0;

typedef struct {
    u8 pad0[8];
    s16 h8;
} Sub20_396C0;

typedef struct {
    u8 pad0[0x1c];
    Sub1C_396C0 *p1c;
    Sub20_396C0 *p20;
    u16 state;
    u8 pad26[2];
    u8 b28;
    u8 pad29[7];
    s32 w30;
    s32 w34;
} Obj_396C0;

typedef struct {
    s32 w0;
    s32 w4;
} Data_0213D914;

extern Data_0213D914 data_0213D914;

extern Obj_396C0 *sub_0208245c(void);
extern void sub_0202a610(s32);
extern s32 sub_020cd124(void);
extern void sub_0202ea00(s32);
extern void sub_0204becc(s32);
extern void func_arm9_02039FC8(Obj_396C0 *);
extern u8 func_arm9_0203AB88(s32, s32, s32, s32);
extern void func_arm9_0203A6B8(Obj_396C0 *);
extern s32 sub_0207a944(u16, s16, s16, s32, u16);
extern void sub_0207c034(s32, s16, s32);
extern void func_arm9_0203A3B0(Obj_396C0 *);
extern void func_0204CCA4(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void func_0204CD00(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void func_0204CD5C(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void func_0204CDB4(s32 a, s32 b, s32 c, s32 d, s32 e);
extern s32 sub_0204cf78(s32);
extern s32 sub_0204d1b0(s16, s16, s16, s32, s32);
extern s32 sub_0204d180(s16, s16, s16, s32, s32);
extern void func_arm9_0203A4E8(Obj_396C0 *);
extern void sub_02067588(u16 *, s32, s32, s32, s32);
extern void func_arm9_02039588(Obj_396C0 *);
extern void sub_0204bfa4(s32);
extern void func_02293848(void);
extern void func_02283EDC(void);
extern void func_021FDEFC(s32);
extern void func_022A50E4(void);
extern void func_022920EC(void);
extern void sub_02075c2c(void);
extern s32 func_02293828(void);
extern s32 func_02283EBC(void);
extern s32 func_021FE644(void);
extern s32 func_022A5EA0(void);
extern s32 func_022920CC(void);
extern s32 sub_02075ec0(void);
extern s32 func_arm9_0202EAFC(s16);
extern void func_arm9_020393A4(void);
extern void func_arm9_02039408(Obj_396C0 *);
extern void sub_020823d8(Obj_396C0 *);
extern void func_arm9_0203B1D0(void);
extern void func_arm9_0203BAF0(void);

void func_arm9_020396C0(void) {
    Obj_396C0 *p = sub_0208245c();

    switch (p->state) {
    case 0:
        sub_0202a610(1);
        sub_0202a610(0x13);
        sub_0202a610(4);
        if (sub_020cd124() != 0) {
            sub_0202ea00(0x53);
        }
        sub_0204becc(0x1c);
        func_arm9_02039FC8(p);
        p->b28 = func_arm9_0203AB88(0, 1, 0, 0);
        func_arm9_0203A6B8(p);
        p->p1c->h4c = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
        sub_0207c034(p->p1c->h4c, 1, -1);
        p->p1c->h50 = sub_0207a944(0x17c, 0xa4, 0xb0, 0xe, 0);
        func_arm9_0203A3B0(p);
        func_0204CCA4(0, 0x100, 0, 0, 4);
        func_0204CCA4(0x900, 0x100, 0, 0, 4);
        func_0204CCA4(0xa00, 0x7fd, 0, 0, 4);
        func_0204CD00(0, 0x100, 0, 0, 4);
        func_0204CD00(0x900, 0x100, 0, 0, 4);
        func_0204CD00(0xa00, 0x7fd, 0, 0, 4);
        p->state++;
        break;
    case 1:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        p->w30 = sub_0204d1b0(2, 0xe, 6, 1, 10000);
        p->w34 = sub_0204d180(2, 0xe, 6, 1, 10000);
        p->state++;
        break;
    case 2:
        func_arm9_0203A4E8(p);
        sub_02067588(&p->state, 0x2332, 2, 0x3f2, 1);
        p->state = 10;
        break;
    case 10:
        break;
    case 0x3f2:
        func_arm9_02039588(p);
        sub_0204bfa4(1);
        func_0204CD5C(0, 0x100, 0, 0, 4);
        func_0204CD5C(0x900, 0x100, 0, 0, 4);
        func_0204CD5C(0xa00, 0x7fd, 0, 0, 4);
        func_0204CDB4(0, 0x100, 0, 0, 4);
        func_0204CDB4(0x900, 0x100, 0, 0, 4);
        func_0204CDB4(0xa00, 0x7fd, 0, 0, 4);
        p->state++;
        break;
    case 0x3f3:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        p->state++;
        break;
    case 0x3f4:
        p->state = 0x14;
        return;
    case 0x2332:
        sub_0204bfa4(3);
        p->state = 0x384;
        return;
    case 0x14:
        switch (p->p20->h8) {
        case 0:
            func_02293848();
            break;
        case 1:
            func_02283EDC();
            break;
        case 2:
            func_021FDEFC(10);
            break;
        case 3:
            sub_0202a610(0xe);
            func_022A50E4();
            break;
        case 4:
            func_022920EC();
            break;
        case 5:
            sub_02075c2c();
            break;
        }
        p->state++;
        return;
    case 0x15:
        switch (p->p20->h8) {
        case 0:
            if (func_02293828() == 1) {
                p->state++;
            }
            break;
        case 1:
            if (func_02283EBC() == 1) {
                p->state++;
            }
            break;
        case 2:
            if (func_021FE644() == 0) {
                sub_0202a610(1);
                p->state++;
            }
            break;
        case 3:
            if (func_022A5EA0() != 0) {
                p->state++;
            }
            break;
        case 4:
            if (func_022920CC() == 1) {
                p->state++;
            }
            break;
        case 5:
            if (sub_02075ec0() == 1) {
                p->state++;
            }
            break;
        }
        return;
    case 0x16:
        if (func_arm9_0202EAFC(0xbc1) != 0) {
            p->state = 0x386;
        } else {
            p->state = 0x1e;
        }
        return;
    case 0x1e:
        func_arm9_020393A4();
        break;
    case 0x384:
        func_0204CD5C(0, 0x100, 0, 0, 4);
        func_0204CD5C(0x900, 0x100, 0, 0, 4);
        func_0204CD5C(0xa00, 0x7fd, 0, 0, 4);
        func_0204CDB4(0, 0x100, 0, 0, 4);
        func_0204CDB4(0x900, 0x100, 0, 0, 4);
        func_0204CDB4(0xa00, 0x7fd, 0, 0, 4);
        p->state++;
        break;
    case 0x385:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        p->state++;
        break;
    case 0x386:
        func_arm9_02039408(p);
        p->state++;
        return;
    case 0x387:
        sub_020823d8(p);
        data_0213D914.w4 = 0;
        return;
    }
    func_arm9_0203B1D0();
    func_arm9_0203BAF0();
}
