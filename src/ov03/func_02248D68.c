#include "types.h"
#include "ov03_h.h"

extern s32 data_02253B88;
extern u8 data_02248CE4[];
void sub_02248dd8(s32);
s32 sub_02011aa8(void *, s32);
void sub_02248db8(s32);

s32 func_ov03_02248D68(void)
{
    s32 r;
    sub_02248dd8(3);
    r = sub_02011aa8(data_02248CE4, data_02253B88);
    if (r == 2) {
        return 1;
    }
    sub_02248db8(r);
    sub_02248dd8(9);
    return 0;
}

