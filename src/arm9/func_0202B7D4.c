#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02082478(void);

void func_arm9_0202B7D4(void) {
    u8 *p = func_arm9_02082478();
    if (p == NULL) {
        return;
    }
    *(u16 *)(p + 0x1E) = 1;
    *(u16 *)(p + 0x22) = *(u16 *)(p + 0x22) & ~0x80;
}
