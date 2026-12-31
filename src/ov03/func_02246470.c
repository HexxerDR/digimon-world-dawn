#include "types.h"

extern s32 sub_0224a618(void);
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_0224a560(s32, s32, s32, s32);

void func_ov03_02246470(s32 a, s32 b)
{
    s32 arr[3];
    s32 cnt;
    s32 i;
    s32 v;

    cnt = sub_0224a618();
    i = 0;
    if (cnt <= 0) {
        return;
    }
    do {
        sub_0224a320((void *)a, i, &arr[0], &arr[1]);
        if (arr[1] >= b && arr[1] < 0xc0) {
            v = 0;
        } else {
            v = 0x200;
        }
        sub_0224a560(a, i, v, 0);
        i++;
    } while (i < cnt);
}
