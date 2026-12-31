#include "types.h"
#include "ov13_m.h"

void sub_020cc730(void);
void sub_0207ac0c(void);
void sub_0207ac30(void);
void sub_0204f2b0(s32);
void sub_0204f2bc(s32);
void sub_0204d430(s32);
void sub_0204d444(s32);
void sub_0207f990(void *);
u8 *sub_0208245c(void);
void sub_020823d8(void);

void func_ov13_022A4F5C(u8 *param_1)
{
    sub_020cc730();
    sub_0207ac0c();
    sub_0207ac30();
    sub_0204f2b0((s8)param_1[0x9e]);
    sub_0204f2bc((s8)param_1[0x9f]);
    sub_0204d430(*(s32 *)(param_1 + 0x54));
    sub_0204d444(*(s32 *)(param_1 + 0x4c));
    sub_0207f990(param_1 + 0x34);
    sub_0207f990(param_1 + 0x1c);
    sub_0208245c();
    sub_020823d8();
}
