#include "types.h"
#include "arm9_j.h"

void sub_02062950(void);

void func_arm9_02062A40(u8 *p) {
    if ((*(u32 *)(p + 0x24) & 0xF0) != 0x10) {
        return;
    }
    *(u16 *)(p + 0x1C) = 2;
    sub_02062950();
}
