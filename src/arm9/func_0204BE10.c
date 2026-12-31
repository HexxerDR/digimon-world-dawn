#include "types.h"

extern u8 g_arm9_0211811C[];
extern void sub_020c3454(u8 *, s32);
extern void sub_020c544c(u8 *, s32, s32);
extern void sub_0204bfe4(void);

void func_arm9_0204BE10(u8 *p)
{
    s32 v;

    if (*(s16 *)(p + 0x20) != -1) {
        return;
    }
    v = *(s16 *)(p + 0x24);
    switch (v) {
    case -2:
        if (g_arm9_0211811C[*(s16 *)(p + 0x22)] == 0) {
            sub_020c3454(p + 0x40, 1);
        } else {
            sub_020c3454(p + 0x44, 1);
        }
        *(s16 *)(p + 0x22) = -1;
        *(s16 *)(p + 0x24) = -1;
        break;
    case -1:
        break;
    default:
        if (g_arm9_0211811C[v] == 0) {
            sub_020c544c(p + 0x40, 0, v);
        } else {
            sub_0204bfe4();
            sub_020c544c(p + 0x44, 0, *(s16 *)(p + 0x24));
        }
        *(s16 *)(p + 0x22) = *(s16 *)(p + 0x24);
        *(s16 *)(p + 0x24) = -1;
        break;
    }
}
