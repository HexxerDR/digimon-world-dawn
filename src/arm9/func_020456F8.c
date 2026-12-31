#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(void);
s32 sub_02054924(void);
void sub_02054914(u8 a);

void func_arm9_020456F8(void) {
    s32 a = (u8)func_arm9_02049800();
    s32 b = sub_02054924();
    sub_02054914((u8)(a | b));
}
