#include "types.h"
#include "arm9_ca.h"

extern s32 tbl_02135A28[];

s32 func_arm9_02030AB0(s32 h)
{
    s32 i = 0;
    do {
        if (h == tbl_02135A28[i]) {
            tbl_02135A28[i] = 0;
            break;
        }
        i++;
    } while (i < 10);
    if (i == 10) {
        return -1;
    }
    sub_0205f204(h, 2);
    sub_0205f204(h, 1);
    sub_0205f204(h, 0);
    return i;
}
