#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x1c];
    u8 *w1c;
} Obj02289364;

s32 func_0205ADF0(s32);
s32 func_02081F10(void *, s32);
s32 func_02081E68(void *, s32);
s32 func_02081FB8(void *, s32);
void func_0204E848(s32, s32);
void func_0204E82C(s32, s32);
void func_02290138(s32, s32);
void func_022900E4(s32, s32);

void func_ov07_02289364(Obj02289364 *o)
{
    s32 *p;

    p = (s32 *)func_0205ADF0(0x82);
    *(s32 *)(o->w1c + 0x0) = func_02081F10(o->w1c + 0xc, p[0]);
    *(s32 *)(o->w1c + 0x4) = func_02081E68(o->w1c + 0x10, p[1]);
    *(s32 *)(o->w1c + 0x8) = func_02081FB8(o->w1c + 0x14, p[2]);
    *(s32 *)(o->w1c + 0x18) = func_02081F10(o->w1c + 0x24, p[0]);
    *(s32 *)(o->w1c + 0x1c) = func_02081E68(o->w1c + 0x28, p[1]);
    *(s32 *)(o->w1c + 0x20) = func_02081FB8(o->w1c + 0x2c, p[2]);
    p = (s32 *)func_0205ADF0(0x60);
    *(s32 *)(o->w1c + 0x30) = func_02081F10(o->w1c + 0x3c, p[0]);
    *(s32 *)(o->w1c + 0x34) = func_02081E68(o->w1c + 0x40, p[1]);
    *(s32 *)(o->w1c + 0x38) = func_02081FB8(o->w1c + 0x44, p[2]);
    func_0204E848(0, 1);
    func_0204E82C(0, 1);
    func_02290138(1, 2);
    func_022900E4(0, 2);
}
