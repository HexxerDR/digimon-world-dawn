#include "types.h"
#include "arm9_j.h"

u32 sub_02049800(void);
void sub_020660fc(u32 a, u16 b);

void func_arm9_02044F90(void) {
    sub_020660fc(sub_02049800(), 0x421);
}
