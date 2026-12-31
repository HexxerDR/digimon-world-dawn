#include "types.h"
#include "ov01_w.h"

void sub_021fd258(s32, s32);

void func_ov01_021FD070(s32 flag)
{
    s32 i = 0;
    if (flag == 0) {
        do {
            sub_021fd258(i, 0);
            i++;
        } while (i < 5);
        return;
    }
    do {
        sub_021fd258(i, 0x40);
        i++;
    } while (i < 5);
}
