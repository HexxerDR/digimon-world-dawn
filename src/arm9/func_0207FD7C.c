#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    u8 *w1c;
    u16 h20;
    u8 pad22[2];
    u8 *w24;
    s32 w28;
    s32 w2c;
} O0207FD7C;

extern O0207FD7C *sub_0208245c(void);
extern void sub_0207f194(u8 *, s32, s32, s32);
extern void sub_0207f158(u8 *, s32, s32, s32);
extern s32 sub_0204cca4(s32, s32, u16, s16, s16);
extern s32 sub_0204cd00(s32, s32, u16, s16, s16);
extern s32 sub_0204cf78(s32);
extern s32 sub_0204d1b0(s16, s16, s16, s32, s32);
extern s32 sub_0204d180(s16, s16, s16, s32, s32);
extern void sub_02058898(s32, s32, s32, u8 *);
extern void sub_02058854(void);
extern void sub_020588d4(s32, s32);
extern void sub_020588f8(s32);
extern void sub_020586dc(void);
extern s32 sub_02058700(void);
extern s32 sub_0204cd5c(s32, s32, u16, s16, s16);
extern s32 sub_0204cdb4(s32, s32, u16, s16, s16);
extern void sub_0207fd20(O0207FD7C *);
extern void func_arm9_020823D8(u8 *);

void func_arm9_0207FD7C(void)
{
    O0207FD7C *o;

    o = sub_0208245c();
    switch (o->h20) {
    case 0:
        sub_0207f194(o->w1c, 0x59, 3, 0);
        sub_0207f158(o->w1c + 0x18, 0x59, 3, 0);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0xa00, 0x7fd, 0, 0, 4);
        o->h20 = o->h20 + 1;
        return;
    case 1:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        o->w28 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
        o->w2c = sub_0204d180(2, 0xe, 6, 1, 0x2710);
        o->h20 = o->h20 + 1;
        return;
    case 2:
        sub_02058898(1, 1, 8, o->w24 + 8);
        sub_02058854();
        sub_020588d4(2, 1);
        sub_020588f8(*(s32 *)o->w24);
        o->h20 = o->h20 + 1;
        return;
    case 3:
        sub_020586dc();
        o->h20 = o->h20 + 1;
        return;
    case 4:
        o->h20 = 10;
        return;
    case 10:
        if (sub_02058700() == 0) {
            return;
        }
        o->h20 = o->h20 + 1;
        return;
    case 11:
        o->h20 = 0x384;
        return;
    case 0x384:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->h20 = o->h20 + 1;
        return;
    case 0x385:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        sub_0207fd20(o);
        o->h20 = o->h20 + 1;
        return;
    case 0x386:
        func_arm9_020823D8((u8 *)o);
        return;
    }
}
