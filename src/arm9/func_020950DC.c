#include "types.h"

s32 sub_02093bb0(s32);
s32 sub_02093af8(void);
void sub_02095098(s32);
void sub_02095090(s32);
void sub_02095074(s32);
void sub_02094f44(s32);

void func_arm9_020950DC(void)
{
    s32 r4;
    s32 k;

    r4 = sub_02093bb0(1);
    k = sub_02093af8();
    if (k < 4) {
        sub_02095098(k);
        return;
    }
    if (k < 5) {
        sub_02095090(k);
        return;
    }
    if (k == 5) {
        sub_02095074(r4);
    } else {
        sub_02094f44(r4);
    }
}
