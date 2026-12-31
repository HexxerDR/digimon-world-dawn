#include "types.h"
#include "ov07_u.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 buf1[0xc];
    s32 w18;
    s32 w1c;
    s32 w20;
    u8 buf2[0xc];
} Sub022912A8;

typedef struct {
    u8 pad0[0x1c];
    Sub022912A8 *sub;
} Obj022912A8;

s32 *func_0205ADF0(s32);
s32 func_02081F10(void *, s32);
s32 func_02081E68(void *, s32);
s32 func_02081FB8(void *, s32);
void func_0204E82C(s32, s32);
void func_0204E848(s32, s32);
void sub_020686c8(s32, s32);
void sub_0206871c(s32, s32);

void func_ov07_022912A8(Obj022912A8 *o)
{
    s32 *q;

    q = func_0205ADF0(0x59);
    o->sub->w0 = func_02081F10((u8 *)o->sub + 0xc, q[0]);
    o->sub->w4 = func_02081E68((u8 *)o->sub + 0x10, q[1]);
    o->sub->w8 = func_02081FB8((u8 *)o->sub + 0x14, q[2]);
    q = func_0205ADF0(0x60);
    o->sub->w18 = func_02081F10((u8 *)o->sub + 0x24, q[0]);
    o->sub->w1c = func_02081E68((u8 *)o->sub + 0x28, q[1]);
    o->sub->w20 = func_02081FB8((u8 *)o->sub + 0x2c, q[2]);
    func_0204E82C(2, 1);
    func_0204E848(2, 1);
    sub_020686c8(0, 2);
    sub_0206871c(1, 2);
}
