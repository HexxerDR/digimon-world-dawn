#include "types.h"
#include "arm9_cb.h"

extern s32 *sub_020cd158_r(s32);

s32 *func_arm9_020CDA0C(s32 key)
{
    s32 i, j;
    s32 *p;
    if (key == 0) {
        return 0;
    }
    i = 0;
    do {
        p = sub_020cd158_r(i);
        if (p[0] != 0) {
            j = 0;
            do {
                if (key == p[j + 0xc]) {
                    return p;
                }
                j++;
            } while (j < 8);
        }
        i++;
    } while (i < 4);
    return 0;
}
