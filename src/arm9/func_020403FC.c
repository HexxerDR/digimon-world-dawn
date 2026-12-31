#include "types.h"
#include "arm9_j.h"

u32 sub_02049800(void);
void sub_020642cc(u16 a);

void func_arm9_020403FC(void) {
    sub_020642cc((u16)sub_02049800());
}
