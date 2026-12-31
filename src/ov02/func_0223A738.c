#include "types.h"
#include "ov02_a.h"

/* 0x0223A738 */
void func_ov02_0223A738(void) {
    s32 i;
    for (i = 0x2F; i >= 0x2C; i--) {
        if (func_02058E64(i)) {
            func_02058DCC(i);
        }
    }
}
