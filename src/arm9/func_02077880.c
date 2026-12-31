#include "types.h"
#include "arm9_j.h"

u32 func_arm9_020778DC(void);

void func_arm9_02077880(void) {
    u8 *o = (u8 *)func_arm9_020778DC();
    u8 *q;
    if (o == 0) {
        return;
    }
    *(u16 *)(o + 0x20) = 2;
    q = *(u8 **)(o + 0x38);
    *(u16 *)(q + 0x1a) = *(u16 *)(q + 0x1a) & ~0x10;
}
