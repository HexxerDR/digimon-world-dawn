#include "types.h"
#include "ov09_k.h"

void sub_02060524(void);
void sub_020cc730(void);
void sub_0207ac0c(void);
void sub_0207ac30(void);
void sub_0204f2b0(s32);
void sub_0204f2bc(s32);
void sub_0204d430(s32);
void sub_0204d444(s32);
void sub_0207f990(void *);
void sub_0208245c(void);
void sub_020823d8(void);

void func_ov09_02287D18(u8 *p)
{
    sub_02060524();
    sub_020cc730();
    sub_0207ac0c();
    sub_0207ac30();
    sub_0204f2b0((s8)p[0x76]);
    sub_0204f2bc((s8)p[0x77]);
    sub_0204d430(*(s32 *)(p + 0x50));
    sub_0204d444(*(s32 *)(p + 0x4c));
    sub_0207f990(p + 0x34);
    sub_0207f990(p + 0x1c);
    sub_0208245c();
    sub_020823d8();
}
