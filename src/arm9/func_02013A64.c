#include "types.h"

typedef struct Lt01Obj_02013A64 {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
} Lt01Obj_02013A64;

typedef struct Lt01Inner_02013A64 {
    u8 pad0[0x14];
    s32 f14;
} Lt01Inner_02013A64;

typedef struct Lt01Arg_02013A64 {
    u8 pad0[0x10];
    Lt01Obj_02013A64 *f10;
    Lt01Inner_02013A64 *f14;
} Lt01Arg_02013A64;

void sub_0200ae30(u8 *);
u8 *sub_0200a298(u8 *, s32);
s32 sub_0200abac(u8 *, u8 *, s32, s32, s32);
s32 sub_0200a95c_r(u8 *, s32, s32);
void sub_0200aa98(u8 *);

// name in newer-version C: unknown (stack-buffer string/record match with a state field at +0xc)
void func_arm9_02013A64(Lt01Arg_02013A64 *p)
{
    u8 buf[0x44];
    Lt01Inner_02013A64 *q = p->f14;
    Lt01Obj_02013A64 *o = p->f10;
    s32 f00;
    s32 f14;
    u8 *ptr;
    s32 r;

    sub_0200ae30(buf);
    f14 = q->f14;
    f00 = o->f00;
    ptr = sub_0200a298((u8 *)q + 0x10, f14);
    if (sub_0200abac(buf, ptr, f00, f00 + o->f04, -1) != 0) {
        r = sub_0200a95c_r(buf, o->f08, o->f04);
        if (o->f04 == r) {
            o->f0c = 2;
        }
        sub_0200aa98(buf);
    }
    if (o->f0c != 2) {
        o->f00 = 0;
        o->f0c = 2;
    }
}


