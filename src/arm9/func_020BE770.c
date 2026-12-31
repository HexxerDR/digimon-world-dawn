#include "types.h"

extern u8 data_0212CCC8[];
extern u8 data_0212CCD0[];

void sub_02019ad4(void *, void *, s32, s32);
void sub_020c1470(void *);

s32 func_arm9_020BE770(u32 *o)
{
    if (o == 0) {
        sub_02019ad4(data_0212CCC8, data_0212CCD0, 0, 0x1b);
    }
    if (o == 0) {
        return 1;
    }
    if (o[9] == 0) {
        return 1;
    }
    o[7] = o[7] + 1;
    ((void (*)(void *))o[9])(o);
    o[7] = o[7] - 1;
    if (o[5] != 0 && o[7] == 0) {
        sub_020c1470(o);
        return 0;
    }
    return 1;
}

