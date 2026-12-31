#include "types.h"
#include "arm9_aa.h"

extern u8 *sub_020cdc34(u8 *, s32);
extern u32 func_arm9_02030C20(u8 *);

s32 func_arm9_020CE040(s32 *o, s32 p1, s32 *a, s32 *b)
{
    u8 group[6] = { 0, 1, 2, 3, 4, 3 };  /* rodata 0x0211C049 */
    u8 weight[5] = { 1, 2, 4, 6, 10 };   /* rodata 0x0211C044 */
    s32 i;
    s32 sum;
    u8 *e;
    s32 k;

    for (i = 0; i < 5; i++) {
        a[i] = 0;
        b[i] = 0;
    }
    if (o == 0 || o[0] == 0) {
        return 0;
    }
    for (k = 0; k < 8 && o[k + 0x14] != 0; k++) {
        e = sub_020cdc34((u8 *)p1, o[k + 0x14]);
        if ((func_arm9_02030C20(e) & 0x14) == 0) {
            a[group[e[0x1e]]]++;
        }
    }
    sum = 0;
    for (i = 0; i < 5; i++) {
        b[i] = weight[i] * a[i];
        sum += b[i];
    }
    return sum;
}
