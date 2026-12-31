#include "types.h"
#include "arm9_ca.h"

void func_arm9_02033D10(void)
{
    s32 i = 0;
    do {
        u8 *p = (u8 *)sub_02032B4C(i);
        if (*(s32 *)p != 0 && (*(u16 *)(p + 0x120) & 2) == 0) {
            if (data_021397E0[0x37] < *(s16 *)(p + 0x76)) {
                data_021397E0[0x37] = *(s16 *)(p + 0x76);
            }
        }
        i++;
    } while (i < 0x28);
}
