#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x1c];
    u8 *p1c;
    u8 pad1[0x5c - 0x20];
    s32 w5c;
    s32 w60;
} Obj02289A08;

void sub_0207f5d4(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sub_0204d180(s32, s32, s32, s32, s32);
void sub_0207f710(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sub_0204d1b0(s32, s32, s32, s32, s32);
void sub_0207f84c(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s16);
void sub_0204b62c(s32, s16, s16);
void sub_0204b64c(s32, s16, s16);

void func_ov07_02289A08(Obj02289A08 *o)
{
    sub_0207f5d4(o->p1c, 3, 0, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
    o->w60 = sub_0204d180(6, 10, 4, 1, 0x2710);
    sub_0207f710(o->p1c, 3, 0, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
    o->w5c = sub_0204d1b0(6, 10, 4, 1, 0x2710);
    sub_0207f84c(o->p1c + 0x30, 0, 5, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}
