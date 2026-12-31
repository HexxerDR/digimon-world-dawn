#include "types.h"
#include "arm9_j.h"

u32 *sub_02033c34(void);

void func_arm9_02079058(void) {
    u32 *p = sub_02033c34();
    *p = *p & 0xC00FFFFF;
}
