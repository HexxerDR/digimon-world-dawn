#include "types.h"
#include "arm9_j.h"

u32 sub_02049800(void);
void sub_02066d8c(u16 a);

void func_arm9_02041678(void) {
    sub_02066d8c((u16)sub_02049800());
}
