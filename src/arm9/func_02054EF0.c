#include "types.h"

extern u8 *func_arm9_02032E70(u16);
extern s32 sub_02054e08(u8, s32);

s32 func_arm9_02054EF0(s32 a, s32 b, s16 *ids)
{
    s32 i;
    s16 mx;
    s32 sum;
    s8 flag;

    flag = 0;
    mx = 0;
    sum = 0;

    for (i = 0; i < 4; i++) {
        u8 *p;
        s32 v;

        if (ids[i] == -1) {
            continue;
        }
        p = func_arm9_02032E70(ids[i]);
        if (p == 0) {
            continue;
        }
        if (p[4] != a) {
            continue;
        }
        v = sub_02054e08(ids[i], b);
        if (*(u16 *)(p + 2) == 0) {
            if (mx < v) {
                mx = v;
            }
            flag = 1;
        } else {
            sum += v;
        }
    }
    if (flag == 1) {
        sum = mx;
    }
    return sum;
}
