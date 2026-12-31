#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02207524[];
extern u8 DAT_02207528[];
extern u8 DAT_02227BF4[];

void sub_021fefcc(void);
void sub_02004934(void *dst, void *src, s32 v);
void sub_0207df58(void *dst, void *src, void *p);
s32 sub_0207dbfc(void *p);
void sub_021ff118(s32 a, u32 b);

void func_ov01_021FF07C(s32 param_1)
{
    u8 auStack_18[0xc];
    u8 auStack_58[0x40];
    s32 iVar2;
    s32 iVar3;

    sub_021fefcc();
    sub_02004934(auStack_18, DAT_02207524, param_1 / 100);
    sub_0207df58(auStack_58, DAT_02207528, auStack_18);
    iVar2 = sub_0207dbfc(auStack_58);
    iVar3 = iVar2 + *(s32 *)(iVar2 + (param_1 % 100) * 4);
    *(s32 *)(DAT_02227BF4 + 0x14) = iVar3;
    *(s32 *)(DAT_02227BF4 + 0x10) = iVar2;
    sub_021ff118(iVar3, 0xffff);
}
