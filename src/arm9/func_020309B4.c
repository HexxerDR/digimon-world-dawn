#include "types.h"

extern void sub_0205f204(s32, s32);
extern s32 tbl_02135A28[];

s32 func_arm9_020309B4(s32 id)
{
    s32 *T = tbl_02135A28;
    s32 i;
    s32 n;
    s32 j;
    s32 m;

    for (i = 0; i < 10; i++) {
        if (id == T[i]) {
            T[i] = 0;
            break;
        }
    }
    if (i == 10) return -1;
    sub_0205f204(id, 2);
    sub_0205f204(id, 1);
    sub_0205f204(id, 0);
    if (i < 5) {
        n = 0;
        for (m = 0; m < 5; m++) {
            if (T[m] != 0) n++;
        }
        if (n < 3) {
            for (j = 0; j < 5; j++) {
                if (T[j + 5] != 0) {
                    m = 0;
                    while (T[m] != 0) m++;
                    T[m] = T[j + 5];
                    T[j + 5] = 0;
                    break;
                }
            }
        }
    }
    if (i == 10) i = -1;
    return i;
}

