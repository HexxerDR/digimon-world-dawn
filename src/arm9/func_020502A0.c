#include "types.h"
#include "arm9_j.h"

u16 *sub_0204fbdc(u8 a);

u8 func_arm9_020502A0(u8 a, s32 idx) {
    u8 *p = (u8 *)sub_0204fbdc(a);
    if (p == NULL || (p + idx)[0x2E] == 0xFF) {
        return 0xFF;
    }
    return (p + idx)[0x2E];
}
