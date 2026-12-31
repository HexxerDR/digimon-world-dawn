#include "types.h"
#include "arm9_cb.h"

extern s32 sub_020cddd4(s32, s32);

s32 func_arm9_020CDA84(s32 *p, s32 x)
{
    s32 i;
    s32 sum;
    if (p == 0 || p[0] == 0) {
        return 0;
    }
    sum = 0;
    i = 0;
    do {
        if (p[12 + i] == 0) {
            break;
        }
        sum += sub_020cddd4(x, p[12 + i]);
        i++;
    } while (i < 8);
    return sum;
}
