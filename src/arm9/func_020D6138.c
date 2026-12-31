#include "types.h"
extern void sub_020e731c(s32, s32);
void func_arm9_020D6138(u8 *o)
{
    switch (*(s32 *)(o + 0x3c)) {
    case 0:
        if (*(s32 *)(o + 0x40) != 1) return;
        sub_020e731c(2, 8);
        return;
    case 1:
        if (*(s32 *)(o + 0x40) == 1) {
            sub_020e731c(2, 9);
            return;
        }
        if (*(s32 *)(o + 0x40) != 2) return;
        sub_020e731c(2, 10);
        return;
    }
}
