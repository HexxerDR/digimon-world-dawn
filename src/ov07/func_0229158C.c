#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x1c];
    u8 *p1c;
    u8 pad1[0x38 - 0x20];
    s32 w38;
    s32 w3c;
} Obj0229158C;

void sub_0207f5d4(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sub_0204d180(s32, s32, s32, s32, s32);
void sub_0207f710(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sub_0204d1b0(s32, s32, s32, s32, s32);
void sub_0207f84c(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s16);
void sub_0204b62c(s32, s16, s16);
void sub_0204b64c(s32, s16, s16);

void func_ov07_0229158C(Obj0229158C *o)
{
    s32 a[6] = {0};
    s32 b[7] = {0};
    sub_0207f710(o->p1c, 0, 0, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
    o->w38 = sub_0204d1b0(2, 14, 6, 1, 0x2710);
    sub_0207f5d4(o->p1c, 0, 0, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
    o->w3c = sub_0204d180(2, 14, 6, 1, 0x2710);
    sub_0207f84c(o->p1c + 0x18, 2, 14, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}
