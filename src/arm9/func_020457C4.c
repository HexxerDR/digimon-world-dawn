#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214AFF8[];

u32 sub_0204bf88(void);

void func_arm9_020457C4(void) {
    *(u16 *)(g_arm9_0214AFF8 + 0xA) = (u16)sub_0204bf88();
}
