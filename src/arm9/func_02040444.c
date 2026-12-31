#include "types.h"
#include "arm9_j.h"

u32 sub_02049800(void);
void sub_02064304(u16 a);

void func_arm9_02040444(void) {
    sub_02064304((u16)sub_02049800());
}
